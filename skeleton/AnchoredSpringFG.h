#pragma once
#include "SpringForceGenerator.h"
#include "core.hpp"

class AnchoredSpringFG : public SpringForceGenerator 
{
public:
	AnchoredSpringFG(double k, double resting, const Vector3& anchorPos);

	virtual ~AnchoredSpringFG() override;
};

