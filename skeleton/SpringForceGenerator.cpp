#include "SpringForceGenerator.h"
#include "Particle.h"

void SpringForceGenerator::applyForce(Particle* particle, double dt)
{
	Vector3D relativePosVector = other->getPos() - particle->getPos();

	const float length = relativePosVector.magnitude();
	const float deltaX = length - restingLength;

	Vector3D force = relativePosVector * deltaX * k;

	particle->addForce(force);
}