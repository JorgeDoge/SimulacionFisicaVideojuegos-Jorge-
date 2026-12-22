#include "BuoyancyForceGenerator.h"
#include "Particle.h"

void BuoyancyForceGenerator::applyForce(Particle* p, const double dt)
{
	updateForce(p);
}

void BuoyancyForceGenerator::updateForce(Particle* p)
{
	float h = p->getPos().y;
	float h0 = liquidParticle->getPos().y;
	float immersed = 0.0f;

	if (h - h0 > height * 0.5) immersed = 0.0f;
	else if (h0 - h > height * 0.5) immersed = 1.0f;
	else immersed = (h0 - h) / height + 0.5;

	Vector3 force = Vector3(0, liquidDensity * volume * immersed * gravity, 0);

	p->addForce(force);
}

BuoyancyForceGenerator::~BuoyancyForceGenerator()
{
	delete liquidParticle;
}