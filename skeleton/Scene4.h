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
#include "SpringForceGenerator.h"
#include "AnchoredSpringFG.h"
#include "BuoyancyForceGenerator.h"

class Scene4 : public Scene {
public:
    explicit Scene4(std::string name) : Scene(std::move(name)) {}

    void init() override {
        // Ejemplo: Creación de una esfera usando las utilidades de render existentes
        //physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(2.0f));
        m_transforms.push_back(new physx::PxTransform(0.0f, 0.0f, 0.0f));
        m_bulletSpeed = 10.0f;

        // Gravedad en la tierra
        m_gravity = -9.81f;

        // Agua
        physx::PxShape* water = CreateShape(physx::PxBoxGeometry(50.0f, 0.1f, 50.0f));
        m_renderItems.push_back(new RenderItem(water, m_transforms[0], Vector4(0.0f, 0.0f, 1.0f, 1.0f)));

        // Springs
        Particle* p1 = new Particle(ParticleData(2.0f, { 0, 70, 0 }, { 0, 0, 0 }, 0.0f, { 0, 0, 0 }));
        Particle* p2 = new Particle(ParticleData(2.0f, { 0, 80, 0 }, { 0, 0, 0 }, 0.0f, { 0, 0, 0 }));

        SpringForceGenerator* f1 = new SpringForceGenerator(1.0f, 10.0f, p1);
        SpringForceGenerator* f2 = new SpringForceGenerator(1.0f, 10.0f, p2);

        m_forceRegistry.add(p2, f1);

        GravityGenerator* gravity = new GravityGenerator();

        m_particles.push_back(p1);
        m_particles.push_back(p2);
        m_forceGenerators.push_back(gravity);
        m_forceGenerators.push_back(f1);
        m_forceGenerators.push_back(f2);
        m_forceRegistry.add(p2, gravity);

        // Anchored spring
        Particle* p3 = new Particle(ParticleData(2.0f, { -10.0f, 120, 0 }, { 0, 0, 0 }, 0.0f, { 0, 0, 0 }));
        AnchoredSpringFG* f3 = new AnchoredSpringFG(1, 10.0f, { 10.0f, 120, 0 });
        m_forceRegistry.add(p3, f3);
        m_forceGenerators.push_back(f3);
        m_particles.push_back(p3);
        m_forceRegistry.add(p3, gravity);

        // Floating box
        physx::PxShape* boxShape = CreateShape(physx::PxBoxGeometry(5.0f, 5.0f, 5.0f));
        boxPos = new physx::PxTransform(0.0f, 40.0f, 0.0f);
        m_transforms.push_back(boxPos);
        box = new RenderItem(boxShape, boxPos, Vector4(1.0f, 1.0f, 0.0f, 1.0f));
        boxCentre = new Particle(ParticleData(2.0f, boxPos->p, { 0, 0, 0 }, 0.0f, { 0, 0, 0 }));
        m_particles.push_back(boxCentre);

        BuoyancyForceGenerator* f4 = new BuoyancyForceGenerator(10.0f, 125.0f, 0.032f, 0.5f,
            new Particle(ParticleData(2.0f, Vector3D(m_transforms[0]->p), { 0, 0, 0 }, 0.0f, { 0, 0, 0 })));
        m_forceGenerators.push_back(f4);
        m_forceRegistry.add(boxCentre, f4);
        m_forceRegistry.add(boxCentre, gravity);
    }

    void update(double dt) override {
        Scene::update(dt);

        boxPos->p = boxCentre->getPos();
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
    RenderItem* box;
    physx::PxTransform* boxPos;
    Particle* boxCentre;
};