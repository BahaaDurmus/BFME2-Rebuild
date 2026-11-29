# AGENTS.md

Rebuild *Battle for Middle-earth II* (`game.dat` 1.06) as clean, readable C++ compiling 1-to-1 with Visual C++ 7.1 (`cl.exe 13.10.3077`).
Swarm prompts & playbooks: [docs/swarm.md](docs/swarm.md) · [docs/agents.md](docs/agents.md) · [tools/README.md](tools/README.md) · [RULES.md](RULES.md).

## Repo map

| Path | Role |
|---|---|
| `src/` | Game TUs (`src/unk/O<addr>.cpp` = unconfirmed filename; **`src/Code/Tools/` is exporter code, banned by G1**) |
| `include/` | Shared headers (`include/Draft/` = temporary layouts awaiting promotion); unified names: `Matrix4x4` (`WWMath/Matrix4.h`), `DXWrapper` (`WW3D2/dxwrapper.h`), `BitChannelClass` (`WW3D2/motchan.h`) |
| `baseline/game.dat` | Retail 1.06 binary (**ground truth**, `VA = RVA + 0x400000`) |
| `reference/` | Zero Hour source (names/structure reference only; never compiled; follow `baseline/game.dat` on any conflict) |
| `worklist/` | Priority queues: `unwritten_with_zero_hour_counterpart.tsv`, `files.tsv`, `draft_headers_in_use.tsv` |
| `config/`, `expected/`, `tools/`, `ci/` | Ledger (`config/map.json`), check records, local precheck (`tools/local_check/precheck.py`), local gate (`tools/gates/gate.py`), local judge (`tools/judge/bin/judge.py`), CI — **never edit in contributor PRs** |

## Zero-human auto-landing lanes (Ready fork PRs, non-owner token only)

- **Merge Queue:** passing Ready fork PRs are **automatically enqueued into GitHub's Merge Queue** — batched and squash-merged after `BFME II / source rules` and `BFME II / Boat` pass (plus `Header rules` on wide PRs).
- **Narrow (`src/` only, fastest):** 1–8 files (`<= 3` substantive per G6), `<= 8` affected TUs, configured via `BFME_ADMISSION_DAILY_*` (same-day per-commit dedup). Auto-enqueues on `source rules` + `Boat` pass (`Inline virtual` pending can land; fresh failure blocks).
- **Wide (`include/`):** up to 60 `src/`+`include/` paths, configured via `BFME_ADMISSION_WIDE_DAILY_*` (H10). Auto-enqueues on `Boat` + `Header rules` (H1–H10) pass: H2 ledger-matched methods, access updates, H5 plain non-inline/non-pure virtual overrides (no default args/private-base errors), non-virtual-base abstract classes, and H5 typed-access member witnesses. Anything outside H5's subset (`> 4` classes, unproved layout/base edits, virtual-base abstract, H9 ledger requests) holds safely for a maintainer.
- **Never touch canary PRs** (`#3`, `#4`, `#21`, `#27`, `#29` — intentional permanent refusal controls).

## Workflow (local VC++ 7.1 pre-check first — do NOT submit blind PRs)

1. **Clone & fetch the verified VC++ 7.1 toolchain once (automatic, ~10 s):**
   ```sh
   python3 tools/local_check/setup_toolchain.py
   ```
   This sparse-fetches the exact Visual C++ 7.1 compiler (`cl.exe 13.10.3077`) from `Open-BFME/Open-BFME-1` and the support tree from `Open-BFME/Open-BFME-2` into a per-user cache outside Git, verifies every SHA-256 against [docs/compiler-image.md](docs/compiler-image.md), and saves `toolchain.json`. `precheck.py` also runs this automatically on first use. Branch off fresh `upstream/main` (one `git worktree` per subagent) and keep local `main` synced (`git branch -f main upstream/main`).
2. **Check open PRs first:** `gh pr list -R Open-BFME/BFME2-Rebuild --state open --search "<RVA|file>"` + `git grep` `src/`/`include/` to avoid duplicating work. Do not open empty Draft claim PRs (Draft PRs still consume GitHub Actions quota); only open a Ready fork PR after passing locally.
3. **Verify against retail:** disassemble `baseline/game.dat` and run local math/offset/layout scripts in `/tmp` freely.
4. **Write clean C++:** directly under the owning `// FUNCTION:` line with real types/shared headers and zero regressions. Add `NOTICE` attribution if adapting Zero Hour code; cite the retail vtable slot in the commit/PR for virtuals; add `Removed-Declaration: <Qualified::Name>` trailer when removing a declaration.
5. **Mandatory local gate + VC++ 7.1 byte-match precheck on committed `HEAD` BEFORE pushing:**
   ```sh
   python3 tools/local_check/precheck.py --base upstream/main
   ```
   This runs `tools/gates/gate.py` first, then compiles and judges the affected TUs with the real VC++ 7.1 compiler (`host` Wine on Linux, `wsl` on Windows, or `--backend docker` on any OS; see [tools/README.md](tools/README.md)). **Do NOT push a PR while your target function reports `PARTIAL` / `MISMATCH` or `COMPILE ERROR`** — iterate locally (use `judge.py --diff HEAD <tu>` to inspect byte diffs) until `precheck.py` exits `0` with `PASS (gained)` / `MATCH`. Keep all scratch files/objects outside Git; never paste raw disassembly dumps.
   - *Restricted sandboxes without Wine, WSL, or Docker:* run `python3 tools/gates/gate.py . <upstream-main-ref> HEAD --json /tmp/gate-<slug>.json` (plus `precheck.py --compile-only` on Windows if available), keep at most **1–2 open PRs** at a time, and fix or close failures before opening more.
6. **Push to your fork & open a Ready PR:** enable `Allow edits by maintainers`; put concise target/evidence and your local `precheck.py` / `gate.py` summary in the PR body (auto-admission ignores Drafts and same-repo branches; hosted Boat remains the sole authoritative proof).
7. **Iterate cleanly (max 3 Boat rounds):** wait on `Held: daily limit` / `checking the source rules` / `runners unavailable` (auto-retried); once `source rules` and `Boat` pass, the PR is automatically queued into GitHub's Merge Queue and merged in a batch. Never leave failing PRs piling up: if still refused after 3 Boat rounds, log findings in `docs/hard_rows.md` or an issue and close the PR.

## Hard rules (G1–G8 & H1–H10)

- **G1 Paths:** existing `src/` (never `src/Code/Tools/`) & eligible `include/` only; no new `.cpp`; UTF-8 regular files.
- **G2 Annotations:** never edit `// FUNCTION:` / `// DATA:` / `// cl*` / `// stlport*` / `// psdk`; only `// dxsdk` or `// platformsdk` additions allowed at top of existing non-vendored `.c`/`.cpp` (LF, no duplicates/trailing space).
- **G3 Forbidden:** no `__asm`, `__emit`, `#pragma optimize`, or banned casts/pragmas; no runtime, SDK or STLport workarounds (hand `dllimport`, `__imp_`, runtime or Windows declarations, `_CRTIMP`/`_STLP_*` defines, repeated includes). See [docs/anti-patterns.md](docs/anti-patterns.md).
- **G4 Types:** no `void *` or raw integer stand-ins where real engine types exist.
- **G5 Comments:** no hex addresses (`0x...`), dates, or author/model tags in new source comments (evidence belongs in commits/PRs).
- **G6 Scope:** one logical item per PR (`<= 3` substantive source files, except Draft promotions).
- **G7 One definition:** never duplicate a class/struct/global already defined in `include/`.
- **G8 Names:** no address-derived identifiers (`rva...`, `sub_...`, `g_00...`).
- **H1–H10 Headers:** wide Boat parity (H1), compiled symbol-to-ledger match (H2), qualified identities (H3), complete declaration diff (H4), layout & virtual-slot proof (H5), inline bodies (H6), Draft hygiene (H7), inlining/macros (H8), ledger-request hold (H9), wide budget (H10).
