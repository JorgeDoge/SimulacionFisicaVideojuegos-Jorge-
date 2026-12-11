#pragma once

#include "ForceGenerator.h"
#include "core.hpp"

class BuoyancyForceGenerator : public ForceGenerator
{
public:
	BuoyancyForceGenerator(float h, float V, float d)
		: ForceGenerator({0, 0, 0}), height(h), volume(V), liquidDensity(d), gravity(9.8f)
	{}

	virtual void updateForce(Particle* particle);
	virtual ~BuoyancyForceGenerator();

protected:
	float height;
	float volume;
	float liquidDensity;
	float gravity;

	Particle* liquidParticle;
};

