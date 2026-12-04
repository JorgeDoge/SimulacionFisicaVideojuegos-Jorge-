#pragma once
#include "Particle.h"

const float MAX_REAL_SPEED = 10000.0f;
const float MAX_SPEED = 100.0f;

class Projectile : public Particle
{
public:
	Projectile(ParticleData& data, const float Damping = 0.98f, Integrator integratorType = Integrator::SemiEuler);

private:
	void scale(const float realSpeed, const Vector3D dir);
};
