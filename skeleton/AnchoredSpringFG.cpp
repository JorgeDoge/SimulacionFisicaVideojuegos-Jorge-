#include "AnchoredSpringFG.h"
#include "Particle.h"

AnchoredSpringFG::AnchoredSpringFG(double k, double resting, const Vector3& anchorPos)
	: SpringForceGenerator(k, resting, new Particle(ParticleData(2.0f, anchorPos, { 0, 0, 0 }, 0.0f, { 0, 0, 0 })))
{
}

AnchoredSpringFG::~AnchoredSpringFG()
{
	delete other;
}