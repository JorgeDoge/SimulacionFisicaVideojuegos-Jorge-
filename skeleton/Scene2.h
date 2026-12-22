#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include <vector>
#include "Vector3D.h"
#include "Particle.h"
#include "Projectile.h"
#include "ParticleSystem.h"
#include "ParticleForceRegistry.h"
#include "Whirlwind.h"
#include "Explosion.h"

class Scene2 : public Scene {
public:
    explicit Scene2(std::string name) : Scene(std::move(name)) {}

    void init() override {
        m_bulletSpeed = 10.0f;

        // Gravedad en la tierra
        m_gravity = -9.81f;

        // "Origen de la explosión"
        physx::PxTransform* originPos = new physx::PxTransform(0.0f, 10.0f, 0.0f);
        m_transforms.push_back(originPos);
        physx::PxShape* expOrigin = CreateShape(physx::PxSphereGeometry(5.0f));
        m_renderItems.push_back(new RenderItem(expOrigin, originPos, Vector4(1.0f, 0.0f, 0.0f, 1.0f)));

        // Sistemas de partículas
        ParticleData particleData(8.0f, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.0f, Vector3D(0.0f, 0, 0.0f));

        DistributionData expDist(20.0f, 1.0f, 1.0f, 1.0f);

        ParticleSystem* expSystem = new ParticleSystem(originPos->p, particleData, expDist);

        m_particleSystems.push_back(expSystem);

        m_forceGenerators.push_back(new GravityGenerator());
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        if (key == 'v' || key == 'V') {
            // Dirección perpendicular al puerto de vista de la cámara
            Vector3D direction = Vector3D(camera.q.rotate(physx::PxVec3(0, 0, -1))).normalize();

            ParticleData bulletData(0.008f, camera.p, direction, 300.0f, Vector3D(0.0f, 0.0f, 0.0f));
            shoot(camera, bulletData); // Dispara un proyectil
        }

        else if (key == 'b' || key == 'B') {
            // Dirección perpendicular al puerto de vista de la cámara
            Vector3D direction = Vector3D(camera.q.rotate(physx::PxVec3(0, 0, -1))).normalize();

            ParticleData basketBallData(0.6f, camera.p, direction, 20.0f, Vector3D(0.0f, 0.0f, 0.0f));
            shoot(camera, basketBallData); // Dispara un proyectil
        }

        else if (key == 'r' || key == 'R') {
            for (ParticleSystem* system : m_particleSystems)
            {
                // Explosión
                Explosion* expForceGen = new Explosion(Vector3D(0.0f, 10.0f, 0.0f), 300.0f);
                system->addForce(expForceGen);
                m_forceGenerators.push_back(expForceGen);
            }
        }

        else if (key == 'g' || key == 'G') {
            m_forceGenerators[0]->setActive(!m_forceGenerators[0]->active()); // Activamos/desactivamos gravedad de nuestros proyectiles
        }
    }

    void shoot(const physx::PxTransform& pos, ParticleData& data)
    {
        // Creamos el proyectil
        Projectile* newProjectile = new Projectile(data);
        m_particles.push_back(newProjectile);
        for (ForceGenerator* force : m_forceGenerators)
            m_forceRegistry.add(newProjectile, force);
    }

private:
    float m_bulletSpeed;
};