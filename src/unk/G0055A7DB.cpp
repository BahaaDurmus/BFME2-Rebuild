// cl: /O1
// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G0055A7DB name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
#include "Common/ScoredKillTracker.h"
#include "Common/Player.h"
#include "Common/PlayerList.h"
#include "GameLogic/Object.h"

// FUNCTION: BFME2 0x0055A7DB size=176 name=?rva0055A7DB@Rva0055A246@@QAEXHPAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0055A892 size=80 name=?rva0055A892@ScoredKillTracker@@QAE_NPBVObject@@@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
bool ScoredKillTracker::rva0055A892(const Object *object)
{
	Player *owner = object->getControllingPlayer();
	if (owner != NULL)
	{
		if (!(m_playerMask & (1 << owner->getPlayerIndex())))
			return false;
	}
	else if (m_playerMask != 0xFFFFF)
	{
		return false;
	}

	Player *player = NULL;
	if (m_playerIndex >= 0)
		player = ThePlayerList->getNthPlayer(m_playerIndex);
	return m_filter.accepts(const_cast<Object *>(object), player);
}
// FUNCTION: BFME2 0x0055A8E2 size=16 name=?setLifetime@ScoredKillTracker@@QAEXI@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0055A8F2 size=18 name=?setFilter@ScoredKillTracker@@QAEXABVRva00360D26Member@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x0055A904 size=16 name=?setFlags@ScoredKillTracker@@QAEXI@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
