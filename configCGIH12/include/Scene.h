#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector> // Necesario para almacenar la lista de vigas

#include "Shader.h"
#include "Model.h"

// Estructura para definir cada pieza del nivel
struct GirderInfo {
    glm::vec3 position;
    //float rotationZ;
    glm::vec3 rotation;
    glm::vec3 scale;
};
//Varios Barriles
struct BarrelData {
    glm::vec3 position;
    float rotationY; // Por si quieres que miren a diferentes lados
    //glm::vec3 rotation;
    glm::vec3 scale;
};

class Scene
{
public:
    Scene();
    ~Scene();

    void Init();
    void Update(float dt);

    void RenderBase(Shader& shader);
    void RenderGirder(Shader& shader);
    void RenderMario(Shader& shader);
    void RenderBarrel(Shader& shader);
    // NUEVO: Método para renderizar el armado del edificio
    void RenderEstructura(Shader& shader);
    
    //
    glm::vec3 marioPos;
    float marioRotation;
    float marioSpeed;

private:
    void DrawBase(Shader& shader);
    void DrawGirder(Shader& shader);
    void DrawMario(Shader& shader);
    void DrawBarrel(Shader& shader);
    // NUEVO: Función paramétrica para duplicar estructuras
    // Controla columnas (cols), pisos (rows), profundidad (depth) y espaciado
    void DrawBuilding(Shader & shader, int cols, int rows, int depth, glm::vec3 startPos, glm::vec3 spacing, glm::vec3 customScale);

private:
    Model* girderModel;
    Model* marioModel;
    Model* baseModel;
    Model* barrelModel;
    Model* EstructuraVigas;

    // Contenedor que guardará todas las vigas del primer nivel
    std::vector<GirderInfo> levelGirders;
    //Varios barriles
    std::vector<BarrelData> levelBarrels;

    // Variables de Animación
    // ==========================================
    float barrelRotation; // Ángulo que aumentará con el tiempo[cite: 10]
    float barrelSpeed; // Velocidad del giro
    bool isAnimationActive;    // Interruptor de animación[cite: 11]
    // ==========================================

};