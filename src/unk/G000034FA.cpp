// cl: /O1 /arch:SSE
// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G000034FA name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
#include <math.h>
#include "Common/GameType.h"
#include "Common/Coord3D.h"
#include "Common/Coord2D.h"
#include "Common/Region2D.h"

static const Real kMathPi = 3.14159265358979323846f;
// FUNCTION: BFME2 0x000034FA size=42 name=?areApproxEqual@@YA_NMMM@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
Bool areApproxEqual(Real a, Real b, Real eps)
{
	Real diff = a - b;
	return (diff < eps && diff > -eps);
}
// FUNCTION: BFME2 0x00003524 size=11 name=?rad2deg@@YAMM@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
Real rad2deg(Real rad)
{
	return rad * (180.0f / kMathPi);
}
// FUNCTION: BFME2 0x0000352F size=11 name=?deg2rad@@YAMM@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
Real deg2rad(Real deg)
{
	return deg * (kMathPi / 180.0f);
}
// FUNCTION: BFME2 0x0000354C size=37 name=??0Coord3D@@QAE@HHH@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003571 size=69 name=?length@Coord3D@@QBEMXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
Real Coord3D::length() const
{
	return (Real)sqrt(x * x + y * y + z * z);
}
// FUNCTION: BFME2 0x000035B6 size=86 name=?normalize@Coord3D@@QAEXXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
void Coord3D::normalize()
{
	Real len = length();
	if (len != 0.0f)
	{
		Real invLen = 1.0f / len;
		x *= invLen;
		y *= invLen;
		z *= invLen;
	}
}
// FUNCTION: BFME2 0x0000360C size=95 name=?crossProduct@Coord3D@@SAXPBV1@0PAV1@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0000366B size=18 name=?zero@Coord3D@@QAEXXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0000367D size=49 name=?sub@Coord3D@@QAEXPBUCoord3DBase@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000036AE size=35 name=?set@Coord3D@@QAEXMMM@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000036D1 size=49 name=?scale@Coord3D@@QAEXM@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0000373B size=26 name=??0Coord2D@@QAE@HH@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003755 size=53 name=?length@Coord2D@@QBEMXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
Real Coord2D::length() const
{
	return (Real)sqrt(x * x + y * y);
}
// FUNCTION: BFME2 0x0000378A size=71 name=?normalize@Coord2D@@QAEXXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
void Coord2D::normalize()
{
	Real len = length();
	if (len != 0.0f)
	{
		x /= len;
		y /= len;
	}
}
// FUNCTION: BFME2 0x0000383D size=42 name=?IsExactlyEqualTo@Coord2D@@QBE_NABV1@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0000388A size=41 name=??_0Coord2D@@QAEAAV0@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000038FB size=27 name=?Negate@Coord2D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003916 size=101 name=?Rotate@Coord2D@@QAEAAV1@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0000397B size=64 name=?Rotate@Coord2D@@QAEAAV1@MM@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000039BB size=80 name=?Rotate@Coord2D@@QAEAAV1@ABV1@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003A0B size=67 name=?Rotate@Coord2D@@QAEAAV1@AAV1@MM@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003A4E size=23 name=?SetXAxis@Coord2D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003A65 size=23 name=?SetYAxis@Coord2D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003A7C size=20 name=?SetMinVect@Coord2D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003A90 size=20 name=?SetMaxVect@Coord2D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003AA4 size=15 name=?SetZero@Coord2D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003C42 size=27 name=??DCoord3D@@QBEMABUCoord3DBase@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003C70 size=97 name=?CrossProduct@Coord3D@@QAEAAV1@ABUCoord3DBase@@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003D04 size=55 name=?Add@Coord3D@@QAEAAV1@ABUCoord3DBase@@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003D3B size=55 name=?Sub@Coord3D@@QAEAAV1@ABUCoord3DBase@@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003D72 size=51 name=?Scale@Coord3D@@QAEAAV1@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003DA5 size=55 name=?Scale@Coord3D@@QAEAAV1@ABUCoord3DBase@@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003DDC size=40 name=?Negate@Coord3D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003E04 size=40 name=?Add2D@Coord3D@@QAEAAV1@ABUCoord3DBase@@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003E2C size=40 name=?Sub2D@Coord3D@@QAEAAV1@ABUCoord3DBase@@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003E54 size=39 name=?Scale2D@Coord3D@@QAEAAV1@ABUCoord3DBase@@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003E7B size=46 name=?Add@Coord3D@@QAEAAV1@ABVCoord2D@@ABUCoord3DBase@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003EA9 size=46 name=?Add@Coord3D@@QAEAAV1@ABUCoord3DBase@@ABVCoord2D@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003ED7 size=53 name=?Sub@Coord3D@@QAEAAV1@ABVCoord2D@@ABUCoord3DBase@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003F0C size=46 name=?Sub@Coord3D@@QAEAAV1@ABUCoord3DBase@@ABVCoord2D@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003F54 size=28 name=?SetXAxis@Coord3D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003F70 size=28 name=?SetYAxis@Coord3D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003F8C size=28 name=?SetZAxis@Coord3D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003FA8 size=25 name=?SetMinVect@Coord3D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003FC1 size=25 name=?SetMaxVect@Coord3D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003FDA size=20 name=?SetZero@Coord3D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00003FEE size=46 name=??G@YA?AVCoord3D@@V0@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
Coord3D operator-(Coord3D v)
{
	Coord3D result;
	result.x = -v.x;
	result.y = -v.y;
	result.z = -v.z;
	return result;
}
// FUNCTION: BFME2 0x0000401C size=93 name=?SetIdentity@Matrix4D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000041DE size=111 name=?Transpose@Matrix4D@@QAEAAV1@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0000424D size=188 name=?Determinant@Matrix4D@@QBEMXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004309 size=246 name=??YMatrix4D@@QAEAAV0@ABV0@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000043FF size=246 name=??ZMatrix4D@@QAEAAV0@ABV0@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000044F5 size=233 name=??XMatrix4D@@QAEAAV0@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000045DE size=223 name=??_0Matrix4D@@QAEAAV0@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000046BD size=150 name=?TransformCoord@Matrix4D@@QAEAAVCoord3D@@ABU2@AAU2@@Z evidence=X:retail PE exports class Coord3D: ??0Matrix4D@@QAE@ABVCoord3D@@@Z tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004753 size=135 name=?RotateCoord@Matrix4D@@QAEAAVCoord3D@@ABU2@AAU2@@Z evidence=X:retail PE exports class Coord3D: ??0Matrix4D@@QAE@ABVCoord3D@@@Z tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x000047DA size=918 name=?Multiply@Matrix4D@@QAEAAV1@ABV1@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004B70 size=79 name=?IsExactlyEqualTo@Matrix4D@@QAE_NABV1@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004BBF size=23 name=?GetXVector@Matrix4D@@QBEAAVCoord3D@@AAU2@@Z evidence=X:retail PE exports class Coord3D: ??0Matrix4D@@QAE@ABVCoord3D@@@Z tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004BD6 size=24 name=?GetYVector@Matrix4D@@QBEAAVCoord3D@@AAU2@@Z evidence=X:retail PE exports class Coord3D: ??0Matrix4D@@QAE@ABVCoord3D@@@Z tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004BEE size=24 name=?GetZVector@Matrix4D@@QBEAAVCoord3D@@AAU2@@Z evidence=X:retail PE exports class Coord3D: ??0Matrix4D@@QAE@ABVCoord3D@@@Z tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004C28 size=6 name=?width@Region2D@@QBEMXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004C2E size=55 name=?isInside@Region2D@@QBE_NABVCoord2D@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
Bool Region2D::isInside(const Coord2D &point) const
{
	return point.x > lo.x && point.x < hi.x && point.y > lo.y && point.y < hi.y;
}
// FUNCTION: BFME2 0x00004C65 size=72 name=?IsExactlyEqualTo@Region2D@@QBE_NABU1@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004CAD size=28 name=??8ICoord2D@@QBE_NABUICoord2DBase@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004CC9 size=28 name=??9ICoord2D@@QBE_NABUICoord2DBase@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004CE5 size=19 name=??YICoord2D@@QAEAAU0@ABUICoord2DBase@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004CF8 size=19 name=??ZICoord2D@@QAEAAU0@ABUICoord2DBase@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004D0B size=25 name=??XICoord2D@@QAEAAU0@H@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004D24 size=25 name=??_0ICoord2D@@QAEAAU0@H@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004D3D size=14 name=?MoveBy@ICoord2D@@QAEAAU1@H@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004D4B size=6 name=?width@IRegion2D@@QBEHXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x00004D51 size=7 name=?height@IRegion2D@@QBEHXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
