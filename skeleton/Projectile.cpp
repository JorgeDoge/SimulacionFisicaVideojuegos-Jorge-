#include "Projectile.h"

Projectile::Projectile(ParticleData& data, const float Damping, const Integrator integratorType)
    : Particle(data, Damping, integratorType)
{
    // Si la velocidad supera el límite, se escalan los datos
    if (data.speed > MAX_SPEED) scale(data.speed, data.dir);
}

void Projectile::scale(const float realSpeed, const Vector3D dir)
{
    float simSpeed = 5 + (20 * realSpeed / MAX_SPEED);

    vel = dir * simSpeed;
    mass = mass * pow(realSpeed / simSpeed, 2);
    accel = accel * pow(simSpeed / realSpeed, 2);
}