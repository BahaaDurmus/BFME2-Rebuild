#!/usr/bin/env python3
"""Fetch and verify the Visual C++ 7.1 toolchain from Open-BFME-1 and Open-BFME-2.

Performs shallow sparse checkouts of only the verified toolchain files into a
per-user cache outside this Git checkout:
  - Open-BFME/Open-BFME-1: inputs/toolchains/vs2003 (cl.exe 13.10.3077 + headers/libs/DLLs)
  - Open-BFME/Open-BFME-2 (pinned revision from tools/README.md): tools/, vendor/stlport*,
    vendor/dxsdk-aug2005, reference/shims

Every pinned binary and DirectX header is then verified byte-for-byte against
docs/compiler-image.md by verify_toolchain.py, and the verified paths are saved
to the per-user toolchain.json that tools/local_check/precheck.py reads.

usage:
  setup_toolchain.py [--cache-dir DIR] [--config FILE] [--refresh]
                     [--no-demangler] [--bfme1-url URL] [--bfme2-url URL] [--json]

Exit status: 0 verified & saved, 1 setup or verification failed, 2 usage error.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
import verify_toolchain  # noqa: E402

CACHE_ENV = "BFME_TOOLCHAIN_CACHE"
DEFAULT_BFME1_URL = "https://github.com/Open-BFME/Open-BFME-1.git"
DEFAULT_BFME2_URL = "https://github.com/Open-BFME/Open-BFME-2.git"
FALLBACK_RUNNER_REV = "39cdd2ca5c409c01b9c08d5dae7b3835c59a8b25"

BFME1_SPARSE_PATHS = ("inputs/toolchains/vs2003",)
BFME2_SPARSE_PATHS = (
    "tools",
    "vendor/stlport",
    "vendor/stlport-4.6",
    "vendor/stlport-4.6-bfme",
    "vendor/dxsdk-aug2005",
    "reference/shims",
)


class ToolchainSetupError(RuntimeError):
    """Automatic toolchain fetch or verification failed."""


def default_cache_dir(environ=None, os_name=None, home=None):
    """Per-user toolchain cache directory outside any Git checkout."""
    environ = os.environ if environ is None else environ
    os_name = os.name if os_name is None else os_name
    home = Path.home() if home is None else Path(home)
    if environ.get(CACHE_ENV):
        return Path(environ[CACHE_ENV]).expanduser()
    if os_name == "nt":
        base = Path(environ["LOCALAPPDATA"]) if environ.get("LOCALAPPDATA") else home / "AppData" / "Local"
        return base / "bfme2-rebuild" / "toolchain"
    base = Path(environ["XDG_CACHE_HOME"]) if environ.get("XDG_CACHE_HOME") else home / ".cache"
    return base / "bfme2-rebuild" / "toolchain"


def default_demangler_path(environ=None, home=None):
    environ = os.environ if environ is None else environ
    home = Path.home() if home is None else Path(home)
    state = Path(environ.get("BFME_JUDGE_STATE", home / ".cache" / "bfme2-judge"))
    return state / "demangle"


def _run(argv, *, cwd=None, run=subprocess.run, description="command"):
    try:
        done = run(argv, cwd=str(cwd) if cwd else None, capture_output=True, text=True)
    except OSError as error:
        raise ToolchainSetupError(f"cannot start {argv[0]} ({description}): {error}") from error
    if done.returncode:
        tail = "\n".join((done.stderr or done.stdout or "").strip().splitlines()[-15:])
        raise ToolchainSetupError(f"{description} failed (exit {done.returncode}):\n{tail}")
    return done


def _sparse_checkout_bfme1(dest, url, *, refresh=False, run=subprocess.run):
    """Shallow sparse-checkout of inputs/toolchains/vs2003 from Open-BFME-1."""
    cl_exe = dest / "inputs" / "toolchains" / "vs2003" / "Program Files" / "Microsoft Visual Studio .NET 2003" / "Vc7" / "bin" / "cl.exe"
    if cl_exe.is_file() and not refresh:
        return dest
    if dest.exists():
        shutil.rmtree(dest)
    dest.parent.mkdir(parents=True, exist_ok=True)
    _run(
        [
            "git",
            "-c",
            "core.autocrlf=false",
            "-c",
            "core.longpaths=true",
            "clone",
            "--filter=blob:none",
            "--no-checkout",
            "--depth=1",
            "--sparse",
            url,
            str(dest),
        ],
        run=run,
        description="sparse-clone Open-BFME-1",
    )
    _run(
        ["git", "-C", str(dest), "sparse-checkout", "set", "--cone", *BFME1_SPARSE_PATHS],
        run=run,
        description="configure Open-BFME-1 sparse paths",
    )
    _run(
        ["git", "-C", str(dest), "-c", "core.autocrlf=false", "-c", "core.longpaths=true", "checkout"],
        run=run,
        description="checkout Open-BFME-1 vs2003 toolchain",
    )
    return dest


def _sparse_checkout_bfme2(dest, url, revision, *, refresh=False, run=subprocess.run):
    """Shallow sparse-checkout of pinned Open-BFME-2 support trees."""
    marker = dest / "vendor" / "stlport-4.6" / "stlport"
    if marker.is_dir() and (dest / "tools").is_dir() and not refresh:
        try:
            head = _run(["git", "-C", str(dest), "rev-parse", "HEAD"], run=run, description="check Open-BFME-2 HEAD").stdout.strip()
            if head == revision:
                return dest
        except ToolchainSetupError:
            pass
    if dest.exists():
        shutil.rmtree(dest)
    dest.mkdir(parents=True, exist_ok=True)
    _run(["git", "-C", str(dest), "init", "-q"], run=run, description="init Open-BFME-2 cache")
    _run(["git", "-C", str(dest), "remote", "add", "origin", url], run=run, description="set Open-BFME-2 remote")
    _run(
        ["git", "-C", str(dest), "sparse-checkout", "set", "--cone", *BFME2_SPARSE_PATHS],
        run=run,
        description="configure Open-BFME-2 sparse paths",
    )
    _run(
        ["git", "-C", str(dest), "fetch", "--filter=blob:none", "--depth=1", "origin", revision],
        run=run,
        description=f"fetch Open-BFME-2 {revision[:12]}",
    )
    _run(
        ["git", "-C", str(dest), "-c", "core.autocrlf=false", "-c", "core.longpaths=true", "checkout", "-q", "FETCH_HEAD"],
        run=run,
        description="checkout Open-BFME-2 support tree",
    )
    return dest


def try_build_demangler(output_path, *, repo_root=REPO_ROOT, which=shutil.which, run=subprocess.run, os_name=None):
    """On POSIX, compile tools/judge/demangle.cpp if c++ and llvm-config are installed."""
    os_name = os.name if os_name is None else os_name
    output_path = Path(output_path)
    if os_name == "nt":
        return None
    if output_path.is_file():
        return output_path
    cxx = which("c++") or which("g++") or which("clang++")
    llvm_cfg = which("llvm-config-18") or which("llvm-config")
    source = Path(repo_root) / "tools" / "judge" / "demangle.cpp"
    if not (cxx and llvm_cfg and source.is_file()):
        return None
    try:
        flags = _run([llvm_cfg, "--ldflags", "--libs", "--system-libs"], run=run, description="llvm-config").stdout.split()
        output_path.parent.mkdir(parents=True, exist_ok=True)
        _run([cxx, "-std=c++17", "-O2", str(source), *flags, "-o", str(output_path)], run=run, description="build demangler")
        return output_path if output_path.is_file() else None
    except ToolchainSetupError:
        return None


def setup(*, cache_dir=None, config_file=None, refresh=False, build_demangler=True,
          bfme1_url=DEFAULT_BFME1_URL, bfme2_url=DEFAULT_BFME2_URL, runner_rev=None,
          repo_root=REPO_ROOT, run=subprocess.run, which=shutil.which, os_name=None, quiet=False):
    """Fetch, verify, and persist the local VC++ 7.1 toolchain configuration."""
    cache_root = Path(cache_dir).expanduser().resolve() if cache_dir else default_cache_dir().resolve()
    if verify_toolchain._inside(cache_root, Path(repo_root)):
        raise ToolchainSetupError(f"{cache_root} is inside this checkout; keep the toolchain cache outside Git")
    target_config = Path(config_file).expanduser().resolve() if config_file else verify_toolchain.config_path()
    if verify_toolchain._inside(target_config, Path(repo_root)):
        raise ToolchainSetupError(f"refusing to write configuration inside this checkout: {target_config}")

    rev = runner_rev or verify_toolchain.runner_revision() or FALLBACK_RUNNER_REV
    bfme1_dir = cache_root / "open-bfme-1"
    bfme2_dir = cache_root / "open-bfme-2"

    if not quiet:
        print(f"Setting up VC++ 7.1 toolchain cache in {cache_root} ...", file=sys.stderr)
    _sparse_checkout_bfme1(bfme1_dir, bfme1_url, refresh=refresh, run=run)
    _sparse_checkout_bfme2(bfme2_dir, bfme2_url, rev, refresh=refresh, run=run)

    vc71_root = bfme1_dir / "inputs" / "toolchains" / "vs2003" / "Program Files" / "Microsoft Visual Studio .NET 2003"
    vcruntime_root = bfme1_dir / "inputs" / "toolchains" / "vs2003"
    roots = verify_toolchain.Roots(vc71=vc71_root, vcruntime=vcruntime_root, runner=bfme2_dir)

    manifest = verify_toolchain.load_manifest()
    dxsdk_entries = (
        verify_toolchain.parse_dxsdk_manifest(verify_toolchain.DXSDK_MANIFEST.read_text(encoding="utf-8"))
        if verify_toolchain.DXSDK_MANIFEST.is_file()
        else {}
    )
    report = verify_toolchain.verify(roots, manifest, dxsdk_entries=dxsdk_entries)
    verify_toolchain.check_runner(report, report.roots.runner)
    if not report.ok:
        raise ToolchainSetupError("downloaded toolchain failed Boat manifest verification:\n  " + "\n  ".join(report.errors))

    demangler = None
    if build_demangler:
        built = try_build_demangler(default_demangler_path(), repo_root=repo_root, which=which, run=run, os_name=os_name)
        if built is not None:
            demangler = str(built)

    saved = verify_toolchain.save_config(report, target_config, demangler=demangler, manifest=manifest)
    return {
        "ok": True,
        "cache_dir": str(cache_root),
        "config_path": str(target_config),
        "config": saved,
        "cl_sha256": report.cl_sha256,
        "demangler": demangler,
        "warnings": report.warnings,
    }


def build_parser():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--cache-dir", type=Path, help="directory outside Git to hold sparse Open-BFME-1/2 checkouts")
    parser.add_argument("--config", type=Path, help="toolchain configuration path (default: per-user location)")
    parser.add_argument("--refresh", action="store_true", help="re-clone the sparse toolchain checkouts from scratch")
    parser.add_argument("--no-demangler", action="store_true", help="skip building the native LLVM demangler")
    parser.add_argument("--bfme1-url", default=DEFAULT_BFME1_URL, help="Open-BFME-1 Git URL")
    parser.add_argument("--bfme2-url", default=DEFAULT_BFME2_URL, help="Open-BFME-2 Git URL")
    parser.add_argument("--json", action="store_true", help="print setup summary as JSON")
    return parser


def main(argv=None):
    args = build_parser().parse_args(argv)
    try:
        result = setup(
            cache_dir=args.cache_dir,
            config_file=args.config,
            refresh=args.refresh,
            build_demangler=not args.no_demangler,
            bfme1_url=args.bfme1_url,
            bfme2_url=args.bfme2_url,
            quiet=args.json,
        )
    except (ToolchainSetupError, verify_toolchain.ManifestError, OSError, ValueError) as error:
        if args.json:
            print(json.dumps({"ok": False, "error": str(error)}, indent=2))
        else:
            print(f"setup_toolchain.py: {error}", file=sys.stderr)
        return 1

    if args.json:
        print(json.dumps({
            "ok": True,
            "cache_dir": result["cache_dir"],
            "config": result["config_path"],
            "cl_sha256": result["cl_sha256"],
            "demangler": result["demangler"],
            "warnings": result["warnings"],
        }, indent=2))
    else:
        print(f"OK: cl.exe {result['cl_sha256']} verified against docs/compiler-image.md.")
        print(f"Saved toolchain config: {result['config_path']}")
        if result["demangler"]:
            print(f"Demangler ready: {result['demangler']}")
        elif os.name != "nt":
            print("Note: native llvm-18 demangler not built (install llvm-18-dev or run precheck.py --backend docker).")
        print("Next: python3 tools/local_check/precheck.py --base origin/main")
    return 0


if __name__ == "__main__":
    sys.exit(main())
