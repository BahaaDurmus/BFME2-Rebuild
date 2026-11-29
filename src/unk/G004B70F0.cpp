// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G004B70F0 name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
#include "GameLogic/Module/ReplaceSelfUpgrade.h"
#include "Common/PlayerList.h"
#include "GameLogic/Object.h"
#include "GameClient/ControlBar.h"
// FUNCTION: BFME2 0x004B70F0 size=32 name=?onBuildComplete@ReplaceSelfUpgrade@@UAEXXZ evidence=X:map request (no_map_row, vtable split, 1 refs) tier=B hypothesis:mm1-gap-unit
void ReplaceSelfUpgrade::onBuildComplete()
{
	Player *local = ThePlayerList->getLocalPlayer();
	if (local == getObject()->getControllingPlayer())
		TheControlBar->markUIDirty();
}

// FUNCTION: BFME2 0x004B74CB size=1088 name=?upgradeImplementation@ReplaceSelfUpgrade@@UAEXXZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x004B790B size=83 name=??0ReplaceSelfUpgradeModuleData@@QAE@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
