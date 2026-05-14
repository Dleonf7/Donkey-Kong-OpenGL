#include "Scene.h"
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// --- GESTIÓN DE MEMORIA ---
// Constructor: Inicializa todos los punteros de modelos a nullptr para evitar accesos a memoria basura
Scene::Scene()
    : girderModel(nullptr), marioModel(nullptr), baseModel(nullptr), barrelModel(nullptr), dkTorso(nullptr), dkArmR(nullptr),
    dkArmL(nullptr), barricade1Model(nullptr), barricade2Model(nullptr), oilBarrelModel(nullptr), gruaModel(nullptr),
    lozaModel(nullptr), luzConstruccionModel(nullptr)
{
}

// Destructor: Libera la memoria dinámica de cada modelo cargado para evitar fugas de memoria (memory leaks)
Scene::~Scene()
{
    if (girderModel != nullptr) { delete girderModel; girderModel = nullptr; }
    if (marioModel != nullptr) { delete marioModel; marioModel = nullptr; }
    if (barrelModel != nullptr) { delete barrelModel; barrelModel = nullptr; }
    if (EstructuraVigas != nullptr) { delete EstructuraVigas; EstructuraVigas = nullptr; }

    // --- DONKEY KONG ---
    if (dkTorso) delete dkTorso;
    if (dkArmR) delete dkArmR;
    if (dkArmL) delete dkArmL;

    if (ladderModel != nullptr) { delete ladderModel; ladderModel = nullptr; }
    if (barricade1Model) delete barricade1Model;
    if (barricade2Model) delete barricade2Model;
    if (oilBarrelModel != nullptr) { delete oilBarrelModel; oilBarrelModel = nullptr; }

    // Liberación de modelos nuevos (Grúa y Loza)
    if (gruaModel != nullptr) { delete gruaModel; gruaModel = nullptr; }
    if (lozaModel != nullptr) { delete lozaModel; lozaModel = nullptr; }

    //Luz
    if (luzConstruccionModel != nullptr) { delete luzConstruccionModel; luzConstruccionModel = nullptr; }

    //Martillo
    if (martilloModel != nullptr) { delete martilloModel; martilloModel = nullptr; }
}

// --- CARGA DE ASSETS E INICIALIZACIÓN ---
void Scene::Init()
{
    // Carga de modelos 3D desde archivos .obj
    girderModel = new Model((char*)"Models/Rampa/source/Rampa_Textura.obj");
    std::cout << "Modelo de viga cargado." << std::endl;

    marioModel = new Model((char*)"Models/Mario/source/Mario_Textura.obj");
    std::cout << "Modelo de Mario cargado." << std::endl;

    // Configuración inicial de Mario
    marioPos = glm::vec3(0.0f, -1.3f, 0.0f); // Posición inicial original
    marioRotation = 0.0f; // Empezamos mirando hacia adelante
    marioSpeed = 5.0f; // Velocidad de movimiento

    // Carga de las 3 piezas de Donkey Kong para animación jerárquica
    dkTorso = new Model((char*)"Models/DonkeyKong/source/Cuerpo_pivote.obj");
    std::cout << "Modelo Donkey Kong cargado." << std::endl;
    dkArmR = new Model((char*)"Models/DonkeyKong/source/BrazoDerecho_pivote.obj");
    dkArmL = new Model((char*)"Models/DonkeyKong/source/BrazoIzquierdo_pivote.obj");

    // Posicionamiento de Donkey Kong en la estructura
    dkPos = glm::vec3(-4.85f, 6.4f, 4.7f);
    dkArmAngle = 0.0f;
    this->dkRotation = 90.0f; // Ajusta este valor hasta que mire a la dirección deseada

    // Carga del suelo y objetos de escenario
    baseModel = new Model((char*)"Models/Concreto/source/concreto_Textura.obj");
    barrelModel = new Model((char*)"Models/Barril/source/Barril_Textura.obj");
    EstructuraVigas = new Model((char*)"Models/ArmadoVigas/source/EstructuraVigas_Textura.obj");

    // Variables de control para la rotación de los barriles que ruedan
    barrelRotation = 0.0f;
    barrelSpeed = 150.0f;

    // Carga de elementos decorativos y funcionales (Escaleras, Barricadas, Aceite)
    ladderModel = new Model((char*)"Models/Escalera/source/escalera.obj");
    barricade1Model = new Model((char*)"Models/Barricada1/source/BarrilesDK1.obj");
    barricade2Model = new Model((char*)"Models/Barricada2/source/Barricada2.obj");
    oilBarrelModel = new Model((char*)"Models/BarrilOil/source/BarrilOil_texturizado.obj");

    //-----------------PEACH----------------------
    peachModel = new Model((char*)"Models/Peach/source/peach_texturizada.obj");
    peachPos = glm::vec3(2.0f, 7.3f, 3.5f); // Posición en la cima
    peachRotation = 0.0f;
    std::cout << "Modelo Peach cargado." << std::endl;

    // Inicializar el arreglo de frames para la animación por Keyframes de Peach
    for (int i = 0; i < MAX_PEACH_FRAMES; i++) {
        peachKeyFrames[i].pos = glm::vec3(0);
        peachKeyFrames[i].rotation = 0;
        peachKeyFrames[i].posInc = glm::vec3(0);
        peachKeyFrames[i].rotInc = 0;
    }
    //-----------------PEACH----------------------

    // Carga de modelos adicionales de ambiente
    gruaModel = new Model((char*)"Models/Grua/source/grua.obj");
    std::cout << "Modelo Grua cargado." << std::endl;
    lozaModel = new Model((char*)"Models/Loza/source/loza.obj");
    std::cout << "Modelo Loza cargado." << std::endl;

    // --- POSICIONES DE LOS BARRILES ESTÁTICOS ---
    levelBarrels.push_back({ glm::vec3(3.5f, -1.3f, 0.0f), 0.0f, glm::vec3(0.2f, 0.2f, 0.2f) });
    levelBarrels.push_back({ glm::vec3(2.5f, -1.8f, 0.0f), 0.0f, glm::vec3(0.05f, 0.05f, 0.05f) });
    levelBarrels.push_back({ glm::vec3(2.25f, -1.3f, 0.0f), 0.0f, glm::vec3(0.05f, 0.05f, 0.05f) });

    // Configuración de barriles dinámicos que recorren las rampas
    levelBarrels.clear(); // Limpiamos para definir solo los barriles de movimiento

    // Barril Rampa 3 (Z = 4.8)
    levelBarrels.push_back({ glm::vec3(-8.0f, 0.9f, 4.8f), 0.0f, glm::vec3(1.5f) });
    // Barril Rampa 4 (Z = 6.5)
    levelBarrels.push_back({ glm::vec3(4.0f, 0.9f, 6.5f), 0.0f, glm::vec3(1.5f) });
    // Barril Rampa 5 (Z = 4.9)
    levelBarrels.push_back({ glm::vec3(-8.0f, 4.4f, 4.9f), 0.0f, glm::vec3(1.5f) });
    // Barril Rampa 6 (Z = 6.4)
    levelBarrels.push_back({ glm::vec3(4.0f, 4.4f, 6.4f), 0.0f, glm::vec3(1.5f) });

    // Inicializar estado del proyectil que lanza Donkey Kong
    projectilePos = dkPos;
    isProjectileActive = false;

    // --- CONFIGURACIÓN DEL NIVEL 25M (Vigas en Zigzag) ---
    // Se definen las plataformas usando vectores para renderizado iterativo
    levelGirders.push_back({ glm::vec3(-9.0f, -1.6f, 13.3f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(3.0f, 0.3f, 1.0f) });
    levelGirders.push_back({ glm::vec3(2.0f, -1.6f, 13.3f), glm::vec3(-4.0f, 90.0f, 0.0f), glm::vec3(3.0f, 0.3f, 0.6f) });
    levelGirders.push_back({ glm::vec3(-7.85f, 0.6f, 11.65f), glm::vec3(6.0f, 90.0f, 0.0f), glm::vec3(3.0f, 0.3f, 1.5f) });
    levelGirders.push_back({ glm::vec3(-7.85f, 0.6f, 13.3f), glm::vec3(-6.0f, 90.0f, 0.0f), glm::vec3(3.0f, 0.3f, 1.5f) });
    levelGirders.push_back({ glm::vec3(-7.85f, 4.1f, 11.65f), glm::vec3(6.0f, 90.0f, 0.0f), glm::vec3(3.0f, 0.3f, 1.5f) });
    levelGirders.push_back({ glm::vec3(-7.85f, 4.1f, 13.3f), glm::vec3(-6.0f, 90.0f, 0.0f), glm::vec3(3.0f, 0.3f, 1.5f) });
    levelGirders.push_back({ glm::vec3(-7.85f, 5.8f, 11.65f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(3.0f, 0.3f, 1.5f) });

    // Configuración de escaleras en el nivel
    levelLadders.clear();
    levelLadders.push_back({ glm::vec3(-2.5f, -0.5f, 6.2f), glm::vec3(-15.0f, 0.0f, 0.0f), glm::vec3(0.3f, 0.2f, 0.3f) });
    levelLadders.push_back({ glm::vec3(-3.5f, 2.5f, 6.2f), glm::vec3(-15.0f, 0.0f, 0.0f), glm::vec3(0.3f, 0.3f, 0.3f) });
    levelLadders.push_back({ glm::vec3(8.0f, 2.5f, 7.7f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.3f, 0.8f, 0.3f) });

    // Barricadas decorativas
    barricade1List.push_back({ glm::vec3(-6.0f, 6.0f, 4.7f), glm::vec3(0.0f, 90.0f, 0.0f), glm::vec3(1.5f, 1.5f, 1.5f) });
    barricade2List.push_back({ glm::vec3(-4.0f, 7.4f, 3.8f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.5f, 1.5f, 1.5f) });

    // Barriles de aceite
    oilBarrelsList.push_back({ glm::vec3(-7.5f, -1.4f, 7.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.6f, 0.6f, 0.6f) });

    // Posición inicial de la grúa
    gruaPos = glm::vec3(-15.0f, -1.3f, 0.0f);
    gruaRotation = -10.0f;

    // Lozas de soporte para personajes y objetos en la cima
    lozaList.clear();
    lozaList.push_back({ glm::vec3(2.0f, 7.3f, 1.5f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.1f, 1.0f) });
    lozaList.push_back({ glm::vec3(-4.0f, 7.3f, 1.5f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.1f, 1.0f) });

    //Luz Construccion
    luzConstruccionModel = new Model((char*)"Models/LuzConstruccion/source/LuzConstruccion.obj");
    luzConstruccionPos = glm::vec3(3.5f, 7.4f, -0.1f);
    luzConstruccionRotation = -70.0f;
    std::cout << "Modelo LuzConstruccion cargado." << std::endl;

    //Martillo
    martilloModel = new Model((char*)"Models/Martillo/source/Martillo.obj");
    // --- DIAGNÓSTICO ---
    if (martilloModel != nullptr)
        std::cout << "[OK] martilloModel apunta a objeto valido" << std::endl;
    else
        std::cout << "[ERROR] martilloModel es nullptr despues de new" << std::endl;

    martilloPos = glm::vec3(-7.3f, 2.65f, 6.0f);
    martilloRotation = 0.0f;
    std::cout << "Martillo en posicion: ("
        << martilloPos.x << ", "
        << martilloPos.y << ", "
        << martilloPos.z << ")" << std::endl;
    std::cout << "Modelo Martillo cargado." << std::endl;
}

// --- RENDERIZADO SEGURO (WRAPPERS) ---
// Métodos Render: Encapsulan el dibujo de cada entidad asegurando que el modelo exista (evita crashes por punteros nulos)
void Scene::RenderBase(Shader& shader) { if (baseModel != nullptr) DrawBase(shader); }
void Scene::RenderGirder(Shader& shader) { if (girderModel != nullptr) DrawGirder(shader); }
void Scene::RenderMario(Shader& shader) { if (marioModel != nullptr) DrawMario(shader); }
void Scene::RenderBarrel(Shader& shader) { if (barrelModel != nullptr) DrawBarrel(shader); }
void Scene::RenderEstructura(Shader& shader) {
    if (EstructuraVigas != nullptr) {
        glm::vec3 espaciadoPersonalizado(2.4f, 1.68f, 2.4f);
        DrawBuilding(shader, 7, 5, 2, glm::vec3(-9.0f, -1.7f, 4.0f), espaciadoPersonalizado, glm::vec3(0.2f));
    }
}
void Scene::RenderLadder(Shader& shader) { if (ladderModel != nullptr) DrawLadder(shader); }
void Scene::RenderBarricades(Shader& shader) {
    if (barricade1Model != nullptr) DrawBarricade1(shader);
    if (barricade2Model != nullptr) DrawBarricade2(shader);
}
void Scene::RenderOilBarrels(Shader& shader) { if (oilBarrelModel != nullptr) DrawOilBarrels(shader); }
void Scene::RenderPeach(Shader& shader) { if (peachModel != nullptr) DrawPeach(shader); }
void Scene::Rendergrua(Shader& shader) { if (gruaModel != nullptr) Drawgrua(shader); }
void Scene::RenderLoza(Shader& shader) { if (lozaModel != nullptr) DrawLoza(shader); }
void Scene::RenderLuzConstruccion(Shader& shader) { if (luzConstruccionModel != nullptr) DrawLuzConstruccion(shader); }
void Scene::RenderMartillo(Shader& shader) { if (martilloModel != nullptr) DrawMartillo(shader); }

// --- LÓGICA DE KEYFRAMES DE PEACH (CINEMÁTICA) ---

// Guarda la pose actual de Peach en el arreglo de frames
void Scene::SavePeachFrame() {
    if (peachFrameIndex < MAX_PEACH_FRAMES) {
        peachKeyFrames[peachFrameIndex].pos = this->peachPos;
        peachKeyFrames[peachFrameIndex].rotation = this->peachRotation;
        peachFrameIndex++;
        std::cout << "Peach Frame guardado: " << peachFrameIndex - 1 << std::endl;
    }
}

// Inicia la reproducción de la secuencia grabada
void Scene::PlayPeachAnimation() {
    if (!isPeachPlaying && peachFrameIndex > 1) {
        this->peachPos = peachKeyFrames[0].pos;
        this->peachRotation = peachKeyFrames[0].rotation;
        peachPlayIndex = 0;
        i_curr_steps = 0;
        isPeachPlaying = true;
        InterpolatePeach();
    }
}

// IMPORTANTE: Calcula la interpolación lineal. Determina el "paso" matemático para ir del Punto A al Punto B de forma fluida.
void Scene::InterpolatePeach() {
    int next = peachPlayIndex + 1;
    peachKeyFrames[peachPlayIndex].posInc = (peachKeyFrames[next].pos - peachKeyFrames[peachPlayIndex].pos) / (float)i_max_steps;
    peachKeyFrames[peachPlayIndex].rotInc = (peachKeyFrames[next].rotation - peachKeyFrames[peachPlayIndex].rotation) / (float)i_max_steps;
}

// Limpia la memoria de frames y regresa a Peach al origen
void Scene::ResetPeachFrames() {
    this->peachFrameIndex = 0;
    this->peachPlayIndex = 0;
    this->i_curr_steps = 0;
    this->isPeachPlaying = false;
    this->peachPos = glm::vec3(2.0f, 7.3f, 3.5f);
    this->peachRotation = 0.0f;
    std::cout << "Memoria de frames limpia. Peach ha vuelto al inicio." << std::endl;
}

// --- TRANSFORMACIONES OPENGL (DIBUJO DE MÁLLAS) ---

void Scene::DrawBase(Shader& shader)
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, -2.0f, 0.0f));
    model = glm::scale(model, glm::vec3(20.0f, 0.2f, 20.0f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
    baseModel->Draw(shader);
}

void Scene::DrawGirder(Shader& shader)
{
    // IMPORTANTE: Instancing mediante bucle. Dibuja el mismo modelo varias veces con diferentes matrices (Transformaciones).
    for (const auto& girder : levelGirders)
    {
        glm::mat4 model(1.0f);
        model = glm::translate(model, girder.position);
        model = glm::rotate(model, glm::radians(girder.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(girder.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::rotate(model, glm::radians(girder.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::scale(model, girder.scale);

        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        girderModel->Draw(shader);
    }
}

void Scene::DrawMario(Shader& shader)
{
    // --- LUZ Y BRILLO DE MARIO ---
    // IMPORTANTE: Inyectamos una luz local exclusiva para que Mario resalte sin afectar al resto del escenario.
    glUniform3f(glGetUniformLocation(shader.Program, "light2.position"), this->marioPos.x, this->marioPos.y + 1.5f, this->marioPos.z);
    glUniform3f(glGetUniformLocation(shader.Program, "light2.ambient"), 0.8f, 0.8f, 0.8f);
    glUniform3f(glGetUniformLocation(shader.Program, "light2.diffuse"), 15.0f, 15.0f, 12.0f);
    glUniform3f(glGetUniformLocation(shader.Program, "light2.specular"), 1.0f, 1.0f, 1.0f);

    glm::mat4 model(1.0f);
    // TRASLACIÓN: Permite el movimiento dinámico basado en variables de control
    model = glm::translate(model, this->marioPos);
    model = glm::rotate(model, glm::radians(marioRotation), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(0.05f, 0.05f, 0.05f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));

    glUniform1i(glGetUniformLocation(shader.Program, "isMario"), true);
    marioModel->Draw(shader);
    glUniform1i(glGetUniformLocation(shader.Program, "isMario"), false);
}

void Scene::DrawBarrel(Shader& shader) {
    for (const auto& barrel : levelBarrels) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, barrel.position);
        // Inclinación visual según la rampa
        model = glm::rotate(model, glm::radians(6.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        // Animación de rodado acumulada en Update
        model = glm::rotate(model, glm::radians(barrelRotation), glm::vec3(0.0f, 0.0f, 1.0f));
        // Orientación para que el modelo cilíndrico ruede sobre su lado
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::scale(model, barrel.scale);
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        barrelModel->Draw(shader);
    }
}

// --- FÍSICA Y ACTUALIZACIÓN POR FRAME ---
// Update: Se ejecuta cada frame. Maneja animaciones y física simple dependiente del deltaTime (dt)
void Scene::Update(float dt) {

    // Animación de Donkey Kong: Oscilación de brazos usando una función seno (Penduleo suave entre -35 y 35 grados)
    static float timer = 0.0f;
    timer += dt * 4.0f;
    dkArmAngle = sin(timer) * 35.0f;

    // IMPORTANTE: Lógica de detección (IA Básica). Compara la distancia lineal 3D. Si Mario se acerca, DK ataca.
    float distance = glm::distance(this->marioPos, this->dkPos);
    isDkAnimated = (distance < detectionRadius);

    if (isDkAnimated) {
        static float timerAnim = 0.0f;
        timerAnim += dt * 5.0f;
        dkArmAngle = 150.0f + sin(timerAnim) * 50.0f; // Sube los brazos

        // Generación de proyectiles al alcanzar el punto máximo del brazo
        if (dkArmAngle > 195.0f && !hasThrownThisSwing) {
            ProjectileData newBarrel;
            newBarrel.pos = dkPos + glm::vec3(0.5f, 0.5f, 0.0f);
            newBarrel.rot = 0.0f;
            activeProjectiles.push_back(newBarrel);
            hasThrownThisSwing = true;
        }

        if (dkArmAngle < 160.0f) {
            hasThrownThisSwing = false;
        }
    }

    // Actualización física de los proyectiles lanzados (movimiento horizontal constante)
    for (size_t i = 0; i < activeProjectiles.size(); i++) {
        activeProjectiles[i].pos.x += 6.0f * dt;
        activeProjectiles[i].rot += 500.0f * dt;

        // Limpieza de memoria: Elimina barriles que salen de la vista
        if (activeProjectiles[i].pos.x > 15.0f) {
            activeProjectiles.erase(activeProjectiles.begin() + i);
            i--;
        }
    }

    // --- FÍSICA DE BARRILES EN RAMPAS (Cálculo trigonométrico de altura) ---
    barrelRotation += 400.0f * dt; // Rotación visual constante

    for (auto& barrel : levelBarrels) {
        // IMPORTANTE: RAMPA 3. Uso de la Tangente. 
        // Si conocemos el cateto adyacente (Avance en X) y el ángulo, la tangente nos da la altura exacta en Y para que ruede pegado a la viga.
        if (barrel.position.z > 4.75f && barrel.position.z < 4.85f) {
            barrel.position.x += 3.5f * dt;
            float deltaX = barrel.position.x - (-8.0f);
            barrel.position.y = 1.1f + (float)tan(glm::radians(-6.0f)) * deltaX;
            if (barrel.position.x > 4.0f) barrel.position.x = -8.0f;
        }
        // RAMPA 4: Movimiento en sentido opuesto (hacia la izquierda)
        else if (barrel.position.z > 6.4f && barrel.position.z < 6.6f) {
            barrel.position.x -= 3.5f * dt;
            float deltaX = barrel.position.x - 4.0f;
            barrel.position.y = 2.3f + (float)tan(glm::radians(6.0f)) * deltaX;
            if (barrel.position.x < -8.0f) barrel.position.x = 4.0f;
        }
        // RAMPA 5: Mismo eje Z que Rampa 3 pero diferente altura base
        else if (barrel.position.z > 4.86f && barrel.position.z < 4.95f) {
            barrel.position.x += 3.5f * dt;
            float deltaX = barrel.position.x - (-8.0f);
            barrel.position.y = 4.6f + (float)tan(glm::radians(-6.0f)) * deltaX;
            if (barrel.position.x > 4.0f) barrel.position.x = -8.0f;
        }
        // RAMPA 6: Nivel superior
        else if (barrel.position.z > 5.9f && barrel.position.z < 6.6f) {
            barrel.position.x -= 3.5f * dt;
            float deltaX = barrel.position.x - 4.0f;
            barrel.position.y = 5.8f + (float)tan(glm::radians(6.0f)) * deltaX;
            if (barrel.position.x < -8.0f) barrel.position.x = 4.0f;
        }
    }

    // Actualización de la animación de Peach paso a paso (Aplica el Incremento Lineal)
    if (isPeachPlaying) {
        if (i_curr_steps >= i_max_steps) {
            peachPlayIndex++;
            if (peachPlayIndex >= peachFrameIndex - 1) {
                isPeachPlaying = false;
                std::cout << "Animacion de Peach finalizada." << std::endl;
            }
            else {
                i_curr_steps = 0;
                InterpolatePeach();
            }
        }
        else {
            this->peachPos += peachKeyFrames[peachPlayIndex].posInc;
            this->peachRotation += peachKeyFrames[peachPlayIndex].rotInc;
            i_curr_steps++;
        }
    }
}

// Dibuja una malla repetitiva de modelos para formar un edificio o estructura de vigas
void Scene::DrawBuilding(Shader& shader, int cols, int rows, int depth,
    glm::vec3 startPos, glm::vec3 spacing, glm::vec3 customScale) {
    // Generación Procedural / Instancing iterativo
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            for (int k = 0; k < depth; k++) {
                glm::mat4 model = glm::mat4(1.0f);
                glm::vec3 currentPos = startPos + glm::vec3(i * spacing.x, j * spacing.y, k * -spacing.z);
                model = glm::translate(model, currentPos);
                model = glm::scale(model, customScale);
                glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
                EstructuraVigas->Draw(shader);
            }
        }
    }
}

// --- MODELADO JERÁRQUICO (Grafo de Escena) ---
// Implementación de Donkey Kong Jerárquico: El torso es el padre de los brazos
void Scene::DrawDonkeyKong(Shader& shader) {
    // IMPORTANTE: NODO PADRE. Sus transformaciones afectan al mundo.
    glm::mat4 mTorso = glm::mat4(1.0f);
    mTorso = glm::translate(mTorso, this->dkPos);
    mTorso = glm::rotate(mTorso, glm::radians(this->dkRotation), glm::vec3(0.0f, 1.0f, 0.0f));
    mTorso = glm::scale(mTorso, glm::vec3(0.05f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(mTorso));
    this->dkTorso->Draw(shader);

    // IMPORTANTE: NODO HIJO. Brazo derecho hereda la matriz mTorso. 
    // Sus transformaciones ahora son RELATIVAS al cuerpo de DK, no al mundo global.
    glm::mat4 mArmR = mTorso;
    mArmR = glm::translate(mArmR, glm::vec3(-1.5f, 2.0f, 0.0f));
    mArmR = glm::rotate(mArmR, glm::radians(this->dkArmAngle), glm::vec3(1.0f, 0.0f, 0.0f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(mArmR));
    this->dkArmR->Draw(shader);

    // Brazo izquierdo: simétrico al derecho
    glm::mat4 mArmL = mTorso;
    mArmL = glm::translate(mArmL, glm::vec3(1.5f, 2.5f, 0.0f));
    mArmL = glm::rotate(mArmL, glm::radians(this->dkArmAngle), glm::vec3(1.0f, 0.0f, 0.0f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(mArmL));
    this->dkArmL->Draw(shader);

    // Renderiza la lista de proyectiles activos de Donkey Kong
    for (const auto& proj : activeProjectiles) {
        glm::mat4 modelProj = glm::mat4(1.0f);
        modelProj = glm::translate(modelProj, proj.pos);
        modelProj = glm::rotate(modelProj, glm::radians(proj.rot), glm::vec3(0.0f, 0.0f, 1.0f));
        modelProj = glm::rotate(modelProj, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        modelProj = glm::scale(modelProj, glm::vec3(0.5f));
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelProj));
        this->barrelModel->Draw(shader);
    }
}

// Funciones iterativas para dibujar objetos múltiples (Escaleras, Lozas, Barriles Aceite)
void Scene::DrawLadder(Shader& shader) {
    for (const auto& ladder : levelLadders) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, ladder.position);
        model = glm::rotate(model, glm::radians(ladder.rotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(ladder.rotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(ladder.rotation.z), glm::vec3(0, 0, 1));
        model = glm::scale(model, ladder.scale);
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        ladderModel->Draw(shader);
    }
}

void Scene::DrawBarricade1(Shader& shader) {
    for (const auto& bar : barricade1List) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, bar.position);
        model = glm::rotate(model, glm::radians(bar.rotation.y), glm::vec3(0, 1, 0));
        model = glm::scale(model, bar.scale);
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        barricade1Model->Draw(shader);
    }
}

void Scene::DrawBarricade2(Shader& shader) {
    for (const auto& bar : barricade2List) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, bar.position);
        model = glm::rotate(model, glm::radians(bar.rotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(bar.rotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(bar.rotation.z), glm::vec3(0, 0, 1));
        model = glm::scale(model, bar.scale);
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        barricade2Model->Draw(shader);
    }
}

void Scene::DrawOilBarrels(Shader& shader) {
    for (const auto& barrel : oilBarrelsList) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, barrel.position);
        model = glm::rotate(model, glm::radians(barrel.rotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(barrel.rotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(barrel.rotation.z), glm::vec3(0, 0, 1));
        model = glm::scale(model, barrel.scale);
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        oilBarrelModel->Draw(shader);
    }
}

void Scene::DrawPeach(Shader& shader) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, this->peachPos);
    model = glm::rotate(model, glm::radians(this->peachRotation), glm::vec3(0, 1, 0));
    model = glm::scale(model, glm::vec3(0.02f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
    peachModel->Draw(shader);
}

void Scene::Drawgrua(Shader& shader) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, this->gruaPos);
    model = glm::rotate(model, glm::radians(this->gruaRotation), glm::vec3(0, 1, 0));
    model = glm::scale(model, glm::vec3(0.3f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
    gruaModel->Draw(shader);
}

void Scene::DrawLoza(Shader& shader) {
    for (const auto& loza : lozaList) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, loza.position);
        model = glm::rotate(model, glm::radians(loza.rotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(loza.rotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(loza.rotation.z), glm::vec3(0, 0, 1));
        model = glm::scale(model, loza.scale);
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        lozaModel->Draw(shader);
    }
}

void Scene::DrawLuzConstruccion(Shader& shader) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, luzConstruccionPos);
    model = glm::rotate(model, glm::radians(luzConstruccionRotation), glm::vec3(0, 1, 0));
    model = glm::scale(model, glm::vec3(0.6f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
    luzConstruccionModel->Draw(shader);
}

void Scene::DrawMartillo(Shader& shader) {
    // IMPORTANTE: glm::mat4(7.0f) escala la diagonal principal de la matriz directamente, 
    // funcionando como un atajo a usar glm::scale, aunque la práctica estándar es iniciar con mat4(1.0f).
    glm::mat4 model = glm::mat4(7.0f);
    model = glm::translate(model, martilloPos);
    model = glm::rotate(model, glm::radians(martilloRotation), glm::vec3(0, 1, 0));
    model = glm::scale(model, glm::vec3(1.0f));
    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
    martilloModel->Draw(shader);
}