#pragma once

#include "Scene.h"
#include "Vector3D.h"
#include "Projectile.h"
#include "ParticleForceRegistry.h"
#include "Whirlwind.h"

class Scene1 : public Scene {
public:
    explicit Scene1(std::string name) : Scene(std::move(name)) {}

    void init() override {
        // Ejemplo: Creación de una esfera usando las utilidades de render existentes
        //physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(2.0f));
        m_transforms.push_back(new physx::PxTransform(0.0f, 0.0f, 0.0f));
        
        // Gravedad en la tierra
        m_gravity = -9.81f;

        // Suelo
        physx::PxShape* floor = CreateShape(physx::PxBoxGeometry(50.0f, 0.1f, 50.0f)); 
        m_renderItems.push_back(new RenderItem(floor, m_transforms[0], Vector4(1.0f, 1.0f, 1.0f, 1.0f)));

        // "Diana"
        physx::PxTransform* targetPos = new physx::PxTransform(0.0f, 20.0f, 0.0f);
        m_transforms.push_back(targetPos);
        physx::PxShape* target = CreateShape(physx::PxSphereGeometry(5.0f));
        m_renderItems.push_back(new RenderItem(target, targetPos, Vector4(0.0f, 0.0f, 1.0f, 1.0f)));

        // Sistemas de partículas
        ParticleData windData(8.0f, Vector3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.0f, Vector3D(0.0f, 0, 0.0f));

        DistributionData windDist(30.0f, 0.1f, 0.1f, 0.1f);

        ParticleSystem* rainSystem = new ParticleSystem(targetPos->p, windData, windDist);
        GravityGenerator* gravity = new GravityGenerator();
        rainSystem->addForce(gravity);
        Whirlwind* hurricane = new Whirlwind(Vector3D(0.0f, 0.0f, 0.0f), 250.0f, 50.0f);
        rainSystem->addForce(hurricane);

        m_particleSystems.push_back(rainSystem);

        m_forceGenerators.push_back(gravity);
        m_forceGenerators.push_back(hurricane);
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        if (key == 'g' || key == 'G') {
            m_forceGenerators[0]->setActive(!m_forceGenerators[0]->active()); // Activamos/desactivamos gravedad
        }

        else if (key == 'h' || key == 'H') {
            m_forceGenerators[1]->setActive(!m_forceGenerators[1]->active()); // Activamos/desactivamos torbellino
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
};