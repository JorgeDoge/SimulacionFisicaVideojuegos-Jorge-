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

class Scene3 : public Scene {
public:
    explicit Scene3(std::string name) : Scene(std::move(name)) {}

    void init() override {
        // Ejemplo: Creación de una esfera usando las utilidades de render existentes
        //physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(2.0f));
        m_transforms.push_back(new physx::PxTransform(0.0f, 0.0f, 0.0f));
        m_bulletSpeed = 10.0f;

        // Gravedad en la tierra
        m_gravity = -9.81f;

        // Suelo
        physx::PxShape* floor = CreateShape(physx::PxBoxGeometry(50.0f, 0.1f, 50.0f));
        m_renderItems.push_back(new RenderItem(floor, m_transforms[0], Vector4(1.0f, 1.0f, 1.0f, 1.0f)));

        // "Diana"
        physx::PxTransform* originPos = new physx::PxTransform(0.0f, 100.0f, 0.0f);
        m_transforms.push_back(originPos);
        physx::PxShape* target = CreateShape(physx::PxSphereGeometry(5.0f));
        m_renderItems.push_back(new RenderItem(target, originPos, Vector4(0.0f, 1.0f, 0.0f, 1.0f)));

        // Sistemas de partículas
        ParticleData waterData(0.1f, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 1.0f, 0.0f), 40.0f, Vector3D(0.0f, 0, 0.0f));

        DistributionData waterDist(0.001f, 0.1f, 0.001f, 0.001f);

        ParticleSystem* fountain1 = new ParticleSystem( { 40.0f, 0.0f, 0.0f }, waterData, waterDist);
        ParticleSystem* fountain2 = new ParticleSystem({ -40.0f, 0.0f, 0.0f }, waterData, waterDist);

        m_particleSystems.push_back(fountain1);
        m_particleSystems.push_back(fountain2);

        GravityGenerator* gravity = new GravityGenerator();
        fountain1->addForce(gravity);
        fountain2->addForce(gravity);
        m_forceGenerators.push_back(gravity);
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        if (key == 'v' || key == 'V') {
            // Dirección perpendicular al puerto de vista de la cámara
            Vector3D direction = Vector3D(camera.q.rotate(physx::PxVec3(0, 0, -1))).normalize();

            ParticleData bulletData(0.008f, camera.p, direction, 1000.0f, Vector3D(0.0f, 0.0f, 0.0f));
            shoot(camera, bulletData); // Dispara un proyectil
        }

        else if (key == 'b' || key == 'B') {
            // Dirección perpendicular al puerto de vista de la cámara
            Vector3D direction = Vector3D(camera.q.rotate(physx::PxVec3(0, 0, -1))).normalize();

            ParticleData basketBallData(0.6f, camera.p, direction, 20.0f, Vector3D(0.0f, 0.0f, 0.0f));
            shoot(camera, basketBallData); // Dispara un proyectil
        }

        else if (key == 'g' || key == 'G') {
            m_forceGenerators[0]->setActive(!m_forceGenerators[0]->active()); // Activamos/desactivamos gravedad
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