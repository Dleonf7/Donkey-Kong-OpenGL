#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp> // NECESARIO para translate/rotate
#include <glm/gtc/type_ptr.hpp>        // NECESARIO para value_ptr
#include <vector> // Necesario para almacenar la lista de vigas

#include "Shader.h"
#include "Model.h"

#define MAX_PEACH_FRAMES 10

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

//Estructura para definir cada escalera
struct LadderInfo {
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
};

struct BarricadeInfo {
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
};

struct ProjectileData {
    glm::vec3 pos;
    float rot;
};

struct PeachFrame {
    glm::vec3 pos;
    float rotation;
    glm::vec3 posInc;
    float rotInc;
};

class Scene {
public:
    Scene();
    ~Scene();

    void Init();
    void Update(float dt);

    void RenderBase(Shader& shader);
    void RenderGirder(Shader& shader);
    void RenderMario(Shader& shader); // Solucionado el error de no miembro
    void RenderBarrel(Shader& shader);
    // NUEVO: Método para renderizar el armado del edificio
    void RenderEstructura(Shader& shader);
    void DrawDonkeyKong(Shader& shader);
    void RenderLadder(Shader& shader); // Método público para llamar desde main
    void RenderBarricades(Shader& shader); // Método para dibujar ambas barricadas
    void RenderOilBarrels(Shader& shader);
    void RenderLoza(Shader& shader);
    void RenderLuzConstruccion(Shader& shader);
    void RenderMartillo(Shader& shader);

    // --- MÉTODOS DE DIBUJO MOVIDOS A PUBLIC ---
    void DrawMario(Shader& shader);
    void DrawPeach(Shader& shader);

    glm::vec3 marioPos;
    float marioRotation;
    float marioSpeed;

    void SavePeachFrame();     // Para guardar el estado actual
    void PlayPeachAnimation(); // Para iniciar la reproducción
    void RenderPeach(Shader& shader);
    void ResetPeachFrames();
    // Variables de control de Peach (públicas para acceso desde main)
    glm::vec3 peachPos;
    float peachRotation;

    //Luz Construcción
    glm::vec3 luzConstruccionPos;
    float luzConstruccionRotation;

    void Rendergrua(Shader& shader); // Método expuesto para el main

private:
    void DrawBase(Shader& shader);
    void DrawGirder(Shader& shader);
    void DrawBarrel(Shader& shader);
    // NUEVO: Función paramétrica para duplicar estructuras
    // Controla columnas (cols), pisos (rows), profundidad (depth) y espaciado
    void DrawBuilding(Shader& shader, int cols, int rows, int depth, glm::vec3 startPos, glm::vec3 spacing, glm::vec3 customScale);
    void DrawLadder(Shader& shader); // Método interno de dibujo
    void DrawBarricade1(Shader& shader);
    void DrawBarricade2(Shader& shader);
    void DrawOilBarrels(Shader& shader);
    void Drawgrua(Shader& shader); // Método interno de dibujo
    void DrawLoza(Shader& shader);
    void DrawLuzConstruccion(Shader& shader);
    void DrawMartillo(Shader& shader);

private:
    Model* girderModel;
    Model* marioModel;
    Model* baseModel;
    Model* barrelModel;
    Model* EstructuraVigas;
    Model* dkTorso;
    Model* dkArmR;
    Model* dkArmL;
    Model* ladderModel;
    Model* barricade1Model;
    Model* barricade2Model;
    Model* oilBarrelModel;
    Model* peachModel;
    Model* gruaModel;
    Model* lozaModel;
    Model* luzConstruccionModel;

    //Martillo
    Model* martilloModel;
    glm::vec3 martilloPos;
    float martilloRotation;

    // Contenedor que guardará todas las vigas del primer nivel
    std::vector<GirderInfo> levelGirders;
    //Varios barriles
    std::vector<BarrelData> levelBarrels;

    // Variables de Animación
    // ==========================================
    float barrelRotation; // Ángulo que aumentará con el tiempo
    float barrelSpeed; // Velocidad del giro
    bool isAnimationActive;    // Interruptor de animación
    // ==========================================

    //Donkey Kong Variables de control
    float dkArmAngle; // Ángulo para animar el movimiento de los brazos
    glm::vec3 dkPos;  // Posición global de Donkey Kong en el nivel
    float dkRotation; // Ángulo de rotación para Donkey Kong

    // Control de Proximidad
    float detectionRadius = 8.0f;
    bool isDkAnimated = false;

    // Barril Proyectil (Independiente)
    glm::vec3 projectilePos;
    float projectileRot = 0.0f;
    bool isProjectileActive = false;
    // =========================================================

    // Contenedor para las escaleras
    std::vector<LadderInfo> levelLadders;

    // Contenedores para las posiciones
    std::vector<BarricadeInfo> barricade1List;
    std::vector<BarricadeInfo> barricade2List;

    //Barriles proyectiles constantes
    std::vector<ProjectileData> activeProjectiles; // Lista de barriles en el aire
    bool hasThrownThisSwing = false; // Para disparar solo una vez por cada subida de brazos

    std::vector<BarricadeInfo> oilBarrelsList;

    // Lógica de Keyframes
    PeachFrame peachKeyFrames[MAX_PEACH_FRAMES];
    int peachFrameIndex = 0;
    int peachPlayIndex = 0;
    bool isPeachPlaying = false;
    int i_max_steps = 190; // Según tu archivo KeyFrames.cpp
    int i_curr_steps = 0;

    void InterpolatePeach();

    //Grua
    glm::vec3 gruaPos;      // Posición de la grúa
    float gruaRotation;     // Rotación en el eje Y

    //Loza
    std::vector<BarricadeInfo> lozaList; // Lista para manejar múltiples lozas
};