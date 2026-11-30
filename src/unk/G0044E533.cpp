// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G0044E533 name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
#include "GameLogic/Module/BloodthirstyUpdate.h"
#include "GameLogic/Module/AIUpdate.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/Object.h"

// FUNCTION: BFME2 0x0044E533 size=119 name=?update@BloodthirstyUpdate@@UAE?AW4UpdateSleepTime@@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
UpdateSleepTime BloodthirstyUpdate::update()
{
	if (m_sacrificeOwnerID != INVALID_ID)
	{
		Object *owner = TheGameLogic->findObjectByID(m_sacrificeOwnerID);
		if (!owner || owner->isEffectivelyDead() || !owner->testStatus(OBJECT_STATUS_BLOODTHIRSTY))
		{
			setSacrificeOwnerID(INVALID_ID);
			Object *obj = getObject();
			obj->clearModelConditionStateForHorde(MODELCONDITION_40);
			obj->setStatus(OBJECT_STATUS_IGNORE_AI_COMMAND, false);
			obj->rva00346C53(OBJECT_STATUS_IGNORE_AI_COMMAND, false);
			obj->getAI()->aiIdle(CMD_FROM_AI);
		}
	}
	return UPDATE_SLEEP(2 * BfmeLogicFramesPerSecond + 1);
}
