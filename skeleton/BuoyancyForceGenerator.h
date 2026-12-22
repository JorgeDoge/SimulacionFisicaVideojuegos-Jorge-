#pragma once

#include "ForceGenerator.h"
#include "core.hpp"

class BuoyancyForceGenerator : public ForceGenerator
{
public:
	BuoyancyForceGenerator(float h, float V, float d, Particle* waterLevel)
		: ForceGenerator({0, 0, 0}), height(h), volume(V), liquidDensity(d), gravity(9.8f), liquidParticle(waterLevel)
	{}

	virtual void updateForce(Particle* particle);
	void applyForce(Particle* particle, const double dt) override;
	virtual ~BuoyancyForceGenerator();

protected:
	float height;
	float volume;
	float liquidDensity;
	float gravity;

	Particle* liquidParticle;
};
