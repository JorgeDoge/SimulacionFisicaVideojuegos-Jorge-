#include "BuoyancyForceGenerator.h"
#include "Particle.h"

void BuoyancyForceGenerator::applyForce(Particle* p, const double dt)
{
	updateForce(p);
}

void BuoyancyForceGenerator::updateForce(Particle* p)
{
	const float h = p->getPos().y;
	const float h0 = liquidParticle->getPos().y;
	float immersed = 0.0f;

	if (h - h0 > height * 0.5) immersed = 0.0f;
	else if (h0 - h > height * 0.5) immersed = 1.0f;
	else immersed = (h0 - h) / height + 0.5;

	if (immersed > 0.0f)
	{
		const Vector3D relativeVel = p->getVel() - liquidParticle->getVel();

		const float k = liquidDensity * volume * gravity / height;
		const float criticalDamping = 2.0f * sqrt(p->getMass() * k);
		const float b = damping * criticalDamping;


		p->addForce(Vector3D(0.0f, liquidDensity * volume * immersed * gravity - b * relativeVel.y, 0.0f));
	}
}

BuoyancyForceGenerator::~BuoyancyForceGenerator()
{
	delete liquidParticle;
}