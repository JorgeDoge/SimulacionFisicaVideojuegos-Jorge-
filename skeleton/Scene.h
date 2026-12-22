#pragma once

#include <string>
#include <vector>
#include "RenderUtils.hpp"
#include "PxPhysicsAPI.h"
#include "Particle.h"
#include "ParticleSystem.h"

using namespace std;

// Clase base para las distintas escenas de la aplicación.
// Provee la interfaz mínima que debe implementar cualquier escena:
// inicialización, limpieza, actualización por frame y manejo de teclado.
class Scene {
public:
    // Construye la escena con un nombre identificador.
    explicit Scene(std::string name) : m_name(std::move(name)) {}
    virtual ~Scene() = default;

    // Inicializa recursos de la escena (físicos, gráficos, datos, ...).
    virtual void init() = 0;

    // Libera los recursos asignados en init().
    virtual void cleanup() {
        for (RenderItem* item : m_renderItems)
            if (item != nullptr) {
                item->release(); // Deregistra y destruye el item
            }

        m_renderItems.clear();

        for (Particle* particle : m_particles)
            if (particle != nullptr) {
                m_forceRegistry.removeParticle(particle);
                delete particle; // Destructor de la particula
            }

        m_particles.clear();

        for (ForceGenerator* force : m_forceGenerators)
            if (force != nullptr) {
                delete force; // Destructor de generadores de fuerzas
            }

        m_forceGenerators.clear();

        for (ParticleSystem* system : m_particleSystems)
            if (system != nullptr) {
                delete system; // Destructor del sistema
            }

        m_particleSystems.clear();
    }

    // Actualiza la lógica de la escena.
    // dt: tiempo en segundos transcurrido desde la última actualización.
    virtual void update(double dt) {
        m_forceRegistry.updateForces(dt);

        for (auto it = m_particles.begin(); it != m_particles.end(); )
        {
            Particle* particle = *it;
            if (particle != nullptr) {
                particle->integrate(dt);
                particle->shortenLifespan(dt);

                if (particle->hasExpired())
                {
                    m_forceRegistry.removeParticle(particle);
                    delete particle;
                    it = m_particles.erase(it);
                }

                else ++it;
            }

            else ++it;
        }

        for (ParticleSystem* system : m_particleSystems)
            if (system != nullptr) {
                system->update(dt);
            }
    }

    // Manejo de pulsación de tecla.
    // Se recibe la tecla pulsada y la transformada de la cámara para
    // permitir respuestas dependientes de la orientación/posición de la cámara.
    // Método opcional que puede ser sobrescrito por escenas que lo necesiten.
    virtual void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {}

    // Devuelve el nombre identificador de la escena.
    [[nodiscard]] const std::string& getName() const { return m_name; }

protected:
    // Nombre de la escena (útil para identificarla en menús o logs).
    std::string m_name;
    float m_gravity;

    vector<physx::PxTransform*> m_transforms;
    vector<RenderItem*> m_renderItems;
    vector<Particle*> m_particles;
    vector<ParticleSystem*> m_particleSystems;
    vector<ForceGenerator*> m_forceGenerators;
    ParticleForceRegistry m_forceRegistry;
};