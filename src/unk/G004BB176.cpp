// cl: /O1
// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G004BB176 name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
#include <stddef.h>
#include "Common/INI.h"
#include "GameLogic/Module/CallHelpOnDamageModuleData.h"

static const FieldParse s_emptyFieldParse[] =
{
	{ 0, 0, 0, 0 }
};

static const FieldParse s_callHelpOnDamageModuleDataFieldParse[] =
{
	{ "DamageTypes", INI::parseDamageTypeFlags, 0, offsetof(CallHelpOnDamageModuleData, m_damageTypes) },
	{ "CallRadius", INI::parseReal, 0, offsetof(CallHelpOnDamageModuleData, m_callRadius) },
	{ "CallDelay", INI::parseDurationUnsignedInt, 0, offsetof(CallHelpOnDamageModuleData, m_callDelay) },
	{ "MoveToAttacker", INI::parseBool, 0, offsetof(CallHelpOnDamageModuleData, m_moveToAttacker) },
	{ "ValidObjects", iniParseObjectFilter, 0, offsetof(CallHelpOnDamageModuleData, m_validObjects) },
	{ 0, 0, 0, 0 }
};

// FUNCTION: BFME2 0x004BB176 size=539 name=?onDamage@HordeTransportContainDamage@@UAEXPAVDamageInfo@@@Z evidence=X:map request (no_map_row, vtable split, 1 refs) tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x004BB3A7 size=116 name=??0CallHelpOnDamageModuleData@@QAE@XZ evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// FUNCTION: BFME2 0x004BB41B size=33 name=?buildFieldParse@CallHelpOnDamageModuleData@@SAXAAVMultiIniFieldParse@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
void CallHelpOnDamageModuleData::buildFieldParse(MultiIniFieldParse &parse)
{
	parse.add(s_emptyFieldParse, 0);
	parse.add(s_callHelpOnDamageModuleDataFieldParse, 0);
}
// FUNCTION: BFME2 0x004BB43C size=46 name=??0CallHelpOnDamage@@QAE@PAVThing@@PBVModuleData@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
