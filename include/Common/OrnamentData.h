#pragma once
#ifndef BFME2_ORNAMENTDATA_H
#define BFME2_ORNAMENTDATA_H

#include "Common/OpacityEnvelope.h"

struct OrnamentData : public OpacityEnvelope
{
	OrnamentData *init() throw();
};

#endif
