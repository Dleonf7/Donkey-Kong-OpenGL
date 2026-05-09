#include "Scene.h"
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Scene::Scene()
    : girderModel(nullptr), marioModel(nullptr), baseModel(nullptr), barrelModel(nullptr), dkTorso(nullptr), dkArmR(nullptr), dkArmL(nullptr),
    barricade1Model(nullptr), barricade2Model(nullptr), oilBarrelModel(nullptr)
{
}

Scene::~Scene()
{
    if (girderModel != nullptr)
    {
        delete girderModel;
        girderModel = nullptr;
    }

    if (marioModel != nullptr)
    {
        delete marioModel;
        marioModel = nullptr;
    }

    if (barrelModel != nullptr)
    {
        delete barrelModel;
        barrelModel = nullptr;
    }

    if (EstructuraVigas != nullptr) 
    {
        delete EstructuraVigas;
        EstructuraVigas = nullptr;
    }

    // --- DONKEY KONG ---
    if (dkTorso) delete dkTorso;
    if (dkArmR) delete dkArmR;
    if (dkArmL) delete dkArmL;

    if (ladderModel != nullptr) 
    {
        delete ladderModel;
        ladderModel = nullptr;
    }

    if (barricade1Model) delete barricade1Model;
    if (barricade2Model) delete barricade2Model;

    if (oilBarrelModel != nullptr) 
    {
        delete oilBarrelModel;
        oilBarrelModel = nullptr;
    }

}

void Scene::Init()
{
    // Carga de modelos
    
    girderModel = new Model((char*)"Models/Rampa/source/Rampa_Textura.obj");
    std::cout << "Modelo de viga cargado." << std::endl;

    marioModel = new Model((char*)"Models/Mario/source/Mario_Textura.obj");
    std::cout << "Modelo de Mario cargado." << std::endl;

    marioPos = glm::vec3(0.0f, -1.3f, 0.0f); // Posición inicial original
    marioRotation = 0.0f; // Empezamos mirando hacia adelante
    marioSpeed = 5.0f; // Velocidad de movimiento

    // Carga de las 3 piezas de Donkey Kong
    dkTorso = new Model((char*)"Models/DonkeyKong/source/Cuerpo_pivote.obj");
    std::cout << "Modelo Donkey Kong cargado." << std::endl;
    dkArmR = new Model((char*)"Models/DonkeyKong/source/BrazoDerecho_pivote.obj");
    dkArmL = new Model((char*)"Models/DonkeyKong/source/BrazoIzquierdo_pivote.obj");
    // Posicionamiento inicial (ajusta según tus coordenadas de vigas)
    
    
    //Posicion de Donkey Kong

    dkPos = glm::vec3(-4.85f, 6.4f, 4.7f); // dkPos = glm::vec3(-7.85f, 5.8f, 4.7f);
    dkArmAngle = 0.0f;
    this->dkRotation = 90.0f; // Ajusta este valor hasta que mire a la dirección deseada
    

    // Carga del modelo de concreto usando la ruta relativa de las carpetas
    baseModel = new Model((char*)"Models/Concreto/source/concreto_Textura.obj");
    std::cout << "Modelo de base de concreto cargado." << std::endl;

    //Barril objeto
    barrelModel = new Model((char*)"Models/Barril/source/Barril_Textura.obj");
    std::cout << "Modelo de barril cargado." << std::endl;
    
    //Estructura de Vigas
    EstructuraVigas = new Model((char*)"Models/ArmadoVigas/source/EstructuraVigas_Textura.obj"); 

    // Variables para la rotacion.
    barrelRotation = 0.0f;
    barrelSpeed = 150.0f; // Grados por segundo

    ladderModel = new Model((char*)"Models/Escalera/source/escalera.obj");
    std::cout << "Modelo de escalera cargado." << std::endl;

    barricade1Model = new Model((char*)"Models/Barricada1/source/BarrilesDK1.obj");
    
    barricade2Model = new Model((char*)"Models/Barricada2/source/Barricada2.obj");

    oilBarrelModel = new Model((char*)"Models/BarrilOil/source/BarrilOil_texturizado.obj");
    std::cout << "Modelo de barril de aceite cargado." << std::endl;
    //-----------------PEACH----------------------
    peachModel = new Model((char*)"Models/Peach/source/peach_texturizada.obj");
    peachPos = glm::vec3(-2.0f, 7.5f, 11.5f); // Posición en la cima
    peachRotation = 0.0f;

    // Inicializar el arreglo de frames
    for (int i = 0; i < MAX_PEACH_FRAMES; i++) {
        peachKeyFrames[i].pos = glm::vec3(0);
        peachKeyFrames[i].rotation = 0;
        peachKeyFrames[i].posInc = glm::vec3(0);
        peachKeyFrames[i].rotInc = 0;
    }
    //-----------------PEACH----------------------



    // --- POSICIONES DE LOS BARRILES ---
    // Barril 1 (Base)
    levelBarrels.push_back({ glm::vec3(3.5f, -1.3f, 0.0f), 0.0f, glm::vec3(0.2f, 0.2f, 0.2f) });
    // Barril 2 (Al lado)
    levelBarrels.push_back({ glm::vec3(2.5f, -1.8f, 0.0f), 0.0f, glm::vec3(0.05f, 0.05f, 0.05f) });
    // Barril 3 (Arriba de los dos anteriores)
    levelBarrels.push_back({ glm::vec3(2.25f, -1.3f, 0.0f), 0.0f, glm::vec3(0.05f, 0.05f, 0.05f) });
    
    // Barril que rueda en la plataforma
    levelBarrels.clear();
    levelBarrels.push_back({
        glm::vec3(-8.0f, 0.9f, 5.2f), // Inicio: X=-18 (Izquierda), Y=2.4 (Arriba), Z=5.3
        0.0f,
        glm::vec3(0.5f, 0.5f, 0.5f)    // Escala del barril
        });

    //Barriles en las rampas 
    levelBarrels.clear();

    // Barril Rampa 3 (Z = 5.2 aprox)
    levelBarrels.push_back({ glm::vec3(-8.0f, 0.9f, 5.2f), 0.0f, glm::vec3(1.5f) });
    // Barril Rampa 4 (Z = 5.3 aprox)
    levelBarrels.push_back({ glm::vec3(4.0f, 0.9f, 6.5f), 0.0f, glm::vec3(1.5f) });
    // Barril Rampa 5 (Z = 5.1 aprox)
    levelBarrels.push_back({ glm::vec3(-8.0f, 4.4f, 5.1f), 0.0f, glm::vec3(1.5f) });
    // Barril Rampa 6 (Z = 4.9 aprox)
    levelBarrels.push_back({ glm::vec3(4.0f, 4.4f, 6.4f), 0.0f, glm::vec3(1.5f) });

    // Inicializar proyectil Lanzamiento de Donkey
    projectilePos = dkPos;
    isProjectileActive = false;

    
    // --- CONFIGURACIÓN DEL NIVEL 25M (ZIGZAG) ---
    //definimos las plataformas principales siguiendo el diseño original

    //Rampa 1 (plataforma estable)
    levelGirders.push_back({ 
    glm::vec3(-9.0f, -1.6f, 13.3f),    // Posicion (x,y,z)
    glm::vec3(0.0f, 90.0f, 0.0f),    //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(3.0f, 0.3f, 1.0f) });   //Scale (x,y,z)

    //Rampa 2 
    levelGirders.push_back({
    glm::vec3(2.0f, -1.6f, 13.3f),     // Posicion (x,y,z)
    glm::vec3(-4.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(3.0f, 0.3f, 0.6f) });   //Scale (x,y,z)

    //Rampa 3
    levelGirders.push_back({
    glm::vec3(-7.85f, 0.6f, 11.65f),     // Posicion (x,y,z)
    glm::vec3(6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(3.0f, 0.3f, 1.5f) });   //Scale (x,y,z)

    //Rampa 4
    levelGirders.push_back({
    glm::vec3(-7.85f, 0.6f, 13.3f),     // Posicion (x,y,z)
    glm::vec3(-6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(3.0f, 0.3f, 1.5f) });   //Scale (x,y,z)

    //Rampa 5
    //levelgirders.push_back({ glm::vec3(-4.0f, 4.6f, 0.0f), 0.0f, glm::vec3(6.0f, 0.3f, 1.0f) });
    levelGirders.push_back({
    glm::vec3(-7.85f, 4.1f, 11.65f),     // Posicion (x,y,z)
    glm::vec3(6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(3.0f, 0.3f, 1.5f) });   //Scale (x,y,z)

    //Rampa 6
    //levelgirders.push_back({ glm::vec3(2.0f, 3.0f, 4.0f), 0.0f, glm::vec3(0.3f, 0.3f, 0.3f) });
    levelGirders.push_back({
    glm::vec3(-7.85f, 4.1f, 13.3f),     // Posicion (x,y,z)
    glm::vec3(-6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(3.0f, 0.3f, 1.5f) });   //Scale (x,y,z)
    
    //Ultima rampa 7
    //levelgirders.push_back({ glm::vec3(2.0f, 3.0f, 4.0f), 0.0f, glm::vec3(0.3f, 0.3f, 0.3f) });
    levelGirders.push_back({
    glm::vec3(-7.85f, 5.8f, 11.65f),     // Posicion (x,y,z)
    glm::vec3(0.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(3.0f, 0.3f, 1.5f) });   //Scale (x,y,z)


    //Escaleras en las Rampa
    levelLadders.clear();
    // ESCALERA 1: Corta (Escala Y = 0.4f)
    levelLadders.push_back({
        glm::vec3(-2.5f, -0.5f, 6.2f),  // Posición
        glm::vec3(-15.0f, 0.0f, 0.0f),  // Rotación
        glm::vec3(0.3f, 0.2f, 0.3f)    // Escala (X, Y, Z)
        });

    // ESCALERA 2: Muy larga (Escala Y = 1.2f)
    levelLadders.push_back({
        glm::vec3(-3.5f, 2.5f, 6.2f),
        glm::vec3(-15.0f, 0.0f, 0.0f),
        glm::vec3(0.3f, 0.3f, 0.3f)    // Estirada en el eje Y
        });
    //Escalera 3: Alta pegada a las rampas
   
    levelLadders.push_back({
        glm::vec3(8.0f, 2.5f, 7.7f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.3f, 0.8f, 0.3f)    // Estirada en el eje Y
        });
    // ... Agrega las demás aquí siguiendo esta lógica ...
    // ... agrega las otras 8 aquí ...


    // Barricada 1: Cerca de Donkey Kong
    barricade1List.push_back({
        glm::vec3(-6.0f, 6.0f, 4.7f), //Posicion
        glm::vec3(0.0f, 90.0f, 0.0f),  //Rotacion
        glm::vec3(1.5f, 1.5f, 1.5f)    //Escala
        });

    // Barricada 2: En la rampa base
    barricade2List.push_back({
        glm::vec3(-4.0f, 7.2f, 3.8f),   // Posicion
        glm::vec3(0.0f, 0.0f, 0.0f),   //Rotacion
        glm::vec3(1.5f, 1.5f, 1.5f)    //Escala 
        });

    //BARRIL Oil ACEITE
    oilBarrelsList.clear();
    // Ejemplo: Un barril de aceite cerca de la base o plataforma
    oilBarrelsList.push_back({
        glm::vec3(-7.5f, -1.4f, 7.0f), // Posición
        glm::vec3(0.0f, 0.0f, 0.0f),    // Rotación (X, Y, Z)
        glm::vec3(0.6f, 0.6f, 0.6f)     // Escala   glm::vec3(0.4f, 0.4f, 0.4f) Buena escala
        });

}

void Scene::RenderBase(Shader& shader)
{
    // Dibujamos usando el modelo cargado de Blender en lugar de los arreglos manuales
    if (baseModel != nullptr)
    {
        DrawBase(shader);
    }
}

void Scene::RenderGirder(Shader& shader)
{
    if (girderModel != nullptr)
    {
        DrawGirder(shader);
    }
}

void Scene::RenderMario(Shader& shader)
{
    if (marioModel != nullptr)
    {
        DrawMario(shader);
    }
}

void Scene::RenderBarrel(Shader& shader)
{
    if (barrelModel != nullptr)
    {
        DrawBarrel(shader);
    }
}

void Scene::RenderEstructura(Shader& shader) {
    if (EstructuraVigas != nullptr) {
        // 1. Definimos el espaciado: (Ancho X, Alto Y, Profundidad Z)
        // Baja el 4.5f (Y) si ves que los pisos siguen separados
        glm::vec3 espaciadoPersonalizado(2.4f, 1.68f, 2.4f);

        // 2. Llamamos a la función con el vector de espaciado
        DrawBuilding(shader, 7, 5, 2, glm::vec3(-9.0f, -1.7f, 4.0f),
            espaciadoPersonalizado, glm::vec3(0.2f));
    }
}

void Scene::RenderLadder(Shader& shader) {
    if (ladderModel != nullptr) {
        DrawLadder(shader);
    }
}

void Scene::RenderBarricades(Shader& shader) {
    if (barricade1Model != nullptr) DrawBarricade1(shader);
    if (barricade2Model != nullptr) DrawBarricade2(shader);
}

void Scene::RenderOilBarrels(Shader& shader) {
    if (oilBarrelModel != nullptr) {
        DrawOilBarrels(shader);
    }
}

void Scene::RenderPeach(Shader& shader) {
    if (peachModel != nullptr) DrawPeach(shader);
}

// PEACH-----------------------------

void Scene::SavePeachFrame() {
    if (peachFrameIndex < MAX_PEACH_FRAMES) {
        peachKeyFrames[peachFrameIndex].pos = this->peachPos;
        peachKeyFrames[peachFrameIndex].rotation = this->peachRotation;
        peachFrameIndex++;
        std::cout << "Peach Frame guardado: " << peachFrameIndex - 1 << std::endl;
    }
}

void Scene::PlayPeachAnimation() {
    if (!isPeachPlaying && peachFrameIndex > 1) {
        // Reset a la posición del primer frame
        this->peachPos = peachKeyFrames[0].pos;
        this->peachRotation = peachKeyFrames[0].rotation;

        peachPlayIndex = 0;
        i_curr_steps = 0;
        isPeachPlaying = true;
        InterpolatePeach();
    }
}

void Scene::InterpolatePeach() {
    int next = peachPlayIndex + 1;
    // Cálculo de incrementos: (Destino - Origen) / pasos
    peachKeyFrames[peachPlayIndex].posInc = (peachKeyFrames[next].pos - peachKeyFrames[peachPlayIndex].pos) / (float)i_max_steps;
    peachKeyFrames[peachPlayIndex].rotInc = (peachKeyFrames[next].rotation - peachKeyFrames[peachPlayIndex].rotation) / (float)i_max_steps;
}

void Scene::ResetPeachFrames() {
    this->peachFrameIndex = 0;     // Reinicia el contador de grabacion
    this->peachPlayIndex = 0;      // Reinicia el indice de reproduccion
    this->i_curr_steps = 0;        // Reinicia los pasos de interpolacion
    this->isPeachPlaying = false;  // Detiene la animacion si estaba corriendo

    // Regresa a Peach a su posicion inicial del Init()
    this->peachPos = glm::vec3(-2.0f, 7.5f, 11.5f);
    this->peachRotation = 0.0f;

    std::cout << "Memoria de frames limpia. Peach ha vuelto al inicio." << std::endl;
}

//PEACH -----------------------------------------



void Scene::DrawBase(Shader& shader)
{
    glm::mat4 model(1.0f);

    // 1. Posicionamos
    model = glm::translate(model, glm::vec3(0.0f, -2.0f, 0.0f));

    // 2. Escalamos (200 es enorme, asegúrate de que tu cámara esté lejos)
    model = glm::scale(model, glm::vec3(10.0f, 0.2f, 10.0f));

    // 3. Enviamos la matriz al Shader
    glUniformMatrix4fv(
        glGetUniformLocation(shader.Program, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    // 4. DIBUJAMOS (Esta es la línea que faltaba conectar)
    baseModel->Draw(shader);
}

void Scene::DrawGirder(Shader& shader)
{
    // Renderizado automatizado de todas las vigas en el vector
    for (const auto& girder : levelGirders)
    {
        glm::mat4 model(1.0f);

        // Traslación según la posición definida en Init()
        model = glm::translate(model, girder.position);

        // Rotación en el eje Z para crear las rampas inclinadas
        
        //model = glm::rotate(model, glm::radians(girder.rotationZ), glm::vec3(0.0f, 0.0f, 1.0f));

        //model = glm::rotate(model, glm::radians(girder.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        //model = glm::rotate(model, glm::radians(girder.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        //model = glm::rotate(model, glm::radians(girder.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        
        model = glm::rotate(model, glm::radians(girder.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(girder.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::rotate(model, glm::radians(girder.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));

        // Escala para ajustar el largo y grosor
        model = glm::scale(model, girder.scale);

        glUniformMatrix4fv(
            glGetUniformLocation(shader.Program, "model"),
            1,
            GL_FALSE,
            glm::value_ptr(model)
        );

        girderModel->Draw(shader);
    }
}

void Scene::DrawMario(Shader& shader)
{
    glm::mat4 model(1.0f);

    // 1. TRASLACIÓN: Usamos la variable dinámica 'marioPos' en lugar de valores fijos[cite: 3, 7]
    // Esto permite que el modelo se mueva en tiempo real según los inputs del teclado.
    model = glm::translate(model, this->marioPos);

    // 2. ROTACIÓN: Aplicamos la rotación sobre el eje Y (0, 1, 0)[cite: 7]
    model = glm::rotate(model, glm::radians(marioRotation), glm::vec3(0.0f, 1.0f, 0.0f));

    // 3. ESCALA: Mantenemos el tamaño que definiste para el modelo
    model = glm::scale(model, glm::vec3(0.05f, 0.05f, 0.05f));

    // 4. ENVÍO DE MATRIZ: Enviamos la transformación al shader activo[cite: 7]
    glUniformMatrix4fv(
        glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));

    // 4. DIBUJO: Renderizamos las mallas del modelo[cite: 7]
    marioModel->Draw(shader);
}

void Scene::DrawBarrel(Shader& shader) {
    for (const auto& barrel : levelBarrels) {
        glm::mat4 model = glm::mat4(1.0f);

        // 1. Traslación a la posición calculada[cite: 3]
        model = glm::translate(model, barrel.position);

        // 2. Inclinación para que el barril esté paralelo a la viga (6 grados)[cite: 3]
        model = glm::rotate(model, glm::radians(6.0f), glm::vec3(0.0f, 0.0f, 1.0f));

        // 3. Sentido de rodado: 
        // Si el barril va a la IZQUIERDA, el giro debe ser POSITIVO (+barrelRotation)
        model = glm::rotate(model, glm::radians(barrelRotation), glm::vec3(0.0f, 0.0f, 1.0f));

        // 4. Orientación inicial (Estar acostado)[cite: 11]
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));

        model = glm::scale(model, barrel.scale);

        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        barrelModel->Draw(shader);
    }
}
//Logica funcion barriles

//void Scene::Update(float dt) {
//    // Aquí es donde debe vivir la lógica de los barriles
//    barrelRotation += barrelSpeed * dt;
//
//    if (barrelRotation >= 360.0f) {
//        barrelRotation -= 360.0f;
//    }
//
//    for (auto& barrel : levelBarrels) {
//        barrel.position.x += 1.5f * dt;
//        if (barrel.position.x > 10.0f) barrel.position.x = -10.0f;
//    }
//}

void Scene::Update(float dt) {
   
    // Animación simple: los brazos oscilan hacia adelante y atrás
    static float timer = 0.0f;
    timer += dt * 4.0f; // Velocidad de la animación
    dkArmAngle = sin(timer) * 35.0f; // Oscilación de -35 a 35 grados

    // 1. LÓGICA DE PROXIMIDAD
    float distance = glm::distance(this->marioPos, this->dkPos);
        isDkAnimated = (distance < detectionRadius);

    //if (isDkAnimated) {
    //    static float timer = 0.0f;
    //    timer += dt * 5.0f;
    //    dkArmAngle = 150.0f + sin(timer) * 50.0f;

    //    // 2. LÓGICA DEL BARRIL QUE LANZA (PROYECTIL)
    //    if (!isProjectileActive && dkArmAngle > 185.0f) {
    //        isProjectileActive = true;
    //        projectilePos = dkPos + glm::vec3(0.5f, 0.5f, 0.0f);
    //    }
    //}
    //else {
    //    // Si no está cerca, los brazos regresan a posición inicial lentamente
    //    // Si Mario NO está cerca, multiplicamos el ángulo por 0.95 cada frame
    //    // Esto hace que el valor de dkArmAngle se acerque a 0 gradualmente.
    //    dkArmAngle *= 0.95f;
    //}

    //if (isProjectileActive) {
    //    projectilePos.x += 4.0f * dt; // El barril lanzado va hacia la derecha
    //    projectileRot += 500.0f * dt;
    //    if (projectilePos.x > 15.0f) isProjectileActive = false;
    //}
        if (isDkAnimated) {
            static float timer = 0.0f;
            timer += dt * 5.0f;
            dkArmAngle = 150.0f + sin(timer) * 50.0f;

            // DETECCIÓN DE LANZAMIENTO:
            // Si los brazos están arriba (> 185) y no hemos lanzado en este balanceo...
            if (dkArmAngle > 195.0f && !hasThrownThisSwing) {
                // Creamos un nuevo proyectil y lo añadimos a la lista
                ProjectileData newBarrel;
                newBarrel.pos = dkPos + glm::vec3(0.5f, 0.5f, 0.0f);
                newBarrel.rot = 0.0f;
                activeProjectiles.push_back(newBarrel);

                hasThrownThisSwing = true; // Bloqueamos hasta el siguiente balanceo
            }

            // Resetear el permiso de lanzamiento cuando los brazos bajen (< 160)
            if (dkArmAngle < 160.0f) {
                hasThrownThisSwing = false;
            }
        }

        // ACTUALIZAR TODOS LOS PROYECTILES ACTIVOS
        for (int i = 0; i < activeProjectiles.size(); i++) {
            activeProjectiles[i].pos.x += 6.0f * dt; // Velocidad del lanzamiento
            activeProjectiles[i].rot += 500.0f * dt;

            // Eliminar barriles que salgan de la pantalla (X > 15)
            if (activeProjectiles[i].pos.x > 15.0f) {
                activeProjectiles.erase(activeProjectiles.begin() + i);
                i--;
            }
        }

    // 3. LÓGICA DE BARRILES EN RAMPAS (4, 5, 6)
    barrelRotation += 400.0f * dt;

    for (auto& barrel : levelBarrels) {
        // RAMPA 3: Se queda igual (Detecta el 5.2f)
        if (barrel.position.z > 5.15f && barrel.position.z < 5.25f) {
            barrel.position.x += 3.5f * dt;
            float deltaX = barrel.position.x - (-8.0f);
            barrel.position.y = 0.9f + tan(glm::radians(-6.0f)) * deltaX;
            if (barrel.position.x > 4.0f) barrel.position.x = -8.0f;
        }
        // RAMPA 4: Ahora detecta el rango de 6.5f
        else if (barrel.position.z > 6.4f && barrel.position.z < 6.6f) {
            barrel.position.x -= 3.5f * dt;
            float deltaX = barrel.position.x - 4.0f;
            barrel.position.y = 2.2f + tan(glm::radians(6.0f)) * deltaX;
            if (barrel.position.x < -8.0f) barrel.position.x = 4.0f;
        }
        // RAMPA 5: Se queda igual (Detecta el 5.1f)
        else if (barrel.position.z > 5.0f && barrel.position.z < 5.15f) {
            barrel.position.x += 3.5f * dt;
            float deltaX = barrel.position.x - (-8.0f);
            barrel.position.y = 4.4f + tan(glm::radians(-6.0f)) * deltaX;
            if (barrel.position.x > 4.0f) barrel.position.x = -8.0f;
        }
        // RAMPA 6: Ahora detecta el rango de 6.0f
        else if (barrel.position.z > 5.9f && barrel.position.z < 6.6f) {
            barrel.position.x -= 3.5f * dt;
            float deltaX = barrel.position.x - 4.0f;
            barrel.position.y = 6.0f + tan(glm::radians(6.0f)) * deltaX;
            if (barrel.position.x < -8.0f) barrel.position.x = 4.0f;
        }
    }

    //PEACH--------------------------------------------------------------------------

    if (isPeachPlaying) {
        if (i_curr_steps >= i_max_steps) {
            peachPlayIndex++;
            if (peachPlayIndex >= peachFrameIndex - 1) {
                isPeachPlaying = false;
                std::cout << "Animacion de Peach finalizada." << std::endl;
            }
            else {
                i_curr_steps = 0;
                InterpolatePeach(); // Siguiente transición
            }
        }
        else {
            // Aplicar movimiento paso a paso
            this->peachPos += peachKeyFrames[peachPlayIndex].posInc;
            this->peachRotation += peachKeyFrames[peachPlayIndex].rotInc;
            i_curr_steps++;
        }
    }

    //PEACH--------------------------------------------------------------------------

}

// Lógica paramétrica con triple bucle para los ejes X, Y y Z
// Scene.cpp
// Implementación de la lógica de dibujo
void Scene::DrawBuilding(Shader& shader, int cols, int rows, int depth,
    glm::vec3 startPos, glm::vec3 spacing, glm::vec3 customScale) {
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            for (int k = 0; k < depth; k++) {
                glm::mat4 model = glm::mat4(1.0f);

                // Multiplicamos cada índice por su respectivo espaciado en el eje
                glm::vec3 currentPos = startPos + glm::vec3(i * spacing.x, j * spacing.y, k * -spacing.z);

                model = glm::translate(model, currentPos);
                model = glm::scale(model, customScale);

                glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
                EstructuraVigas->Draw(shader);
            }
        }
    }
}

void Scene::DrawDonkeyKong(Shader& shader) {
    // 1. MATRIZ DEL TORSO (PADRE RAÍZ)
    // Se define la base de la transformación para todo el modelo jerárquico.
    glm::mat4 mTorso = glm::mat4(1.0f);
    // Trasladamos a la posición global definida en dkPos.
    mTorso = glm::translate(mTorso, this->dkPos);
    // Aplicamos la rotación sobre el eje Y para orientar a Donkey Kong hacia Mario.
    mTorso = glm::rotate(mTorso, glm::radians(this->dkRotation), glm::vec3(0.0f, 1.0f, 0.0f));
    // Escalamos el torso al tamaño general del modelo (0.05f).
    mTorso = glm::scale(mTorso, glm::vec3(0.05f));

    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(mTorso));
    this->dkTorso->Draw(shader);

    // 2. BRAZO DERECHO (HIJO)
    // Hereda la transformación del torso (posición, rotación global y escala).
    glm::mat4 mArmR = mTorso;
    // Posicionamos el brazo respecto al centro del torso.
    mArmR = glm::translate(mArmR, glm::vec3(-1.5f, 2.0f, 0.0f));
    // Rotamos el brazo sobre el eje X para la animación de lanzamiento.
    mArmR = glm::rotate(mArmR, glm::radians(this->dkArmAngle), glm::vec3(1.0f, 0.0f, 0.0f));

    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(mArmR));
    this->dkArmR->Draw(shader);

    // 3. BRAZO IZQUIERDO (HIJO)
    // Hereda también del torso para moverse en conjunto con el resto del cuerpo.
    glm::mat4 mArmL = mTorso;
    // Posicionamos el brazo izquierdo de forma simétrica al derecho.
    mArmL = glm::translate(mArmL, glm::vec3(1.5f, 2.5f, 0.0f));
    // SINCRONIZACIÓN: Ambos brazos usan dkArmAngle positivo para simular el saque de manos.
    mArmL = glm::rotate(mArmL, glm::radians(this->dkArmAngle), glm::vec3(1.0f, 0.0f, 0.0f));

    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(mArmL));
    this->dkArmL->Draw(shader);

    // 4. DIBUJO DE LA RÁFAGA DE PROYECTILES
    // Sustituimos el bloque 'if' único por un bucle que recorre todos los barriles activos.
    for (const auto& proj : activeProjectiles) {
        glm::mat4 modelProj = glm::mat4(1.0f);
        // Usamos la posición individual de cada proyectil almacenada en el vector.
        modelProj = glm::translate(modelProj, proj.pos);
        // Aplicamos la rotación de rodado (animación) sobre el eje Z.
        modelProj = glm::rotate(modelProj, glm::radians(proj.rot), glm::vec3(0.0f, 0.0f, 1.0f));
        // Orientación inicial: acostamos el barril 90 grados para que ruede correctamente.
        modelProj = glm::rotate(modelProj, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        // Escalamos cada barril de la ráfaga (0.5f).
        modelProj = glm::scale(modelProj, glm::vec3(0.5f));

        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelProj));
        this->barrelModel->Draw(shader);
    }
}

void Scene::DrawLadder(Shader& shader) {
    for (const auto& ladder : levelLadders) {
        glm::mat4 model = glm::mat4(1.0f);

        // 1. Traslación
        model = glm::translate(model, ladder.position);

        // 2. Rotación (en X, Y y Z según el vector definido)
        model = glm::rotate(model, glm::radians(ladder.rotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(ladder.rotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(ladder.rotation.z), glm::vec3(0, 0, 1));

        // 3. Escala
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
        model = glm::scale(model, bar.scale); // Escala independiente
        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        barricade1Model->Draw(shader);
    }
}

void Scene::DrawBarricade2(Shader & shader) {
        for (const auto& bar : barricade2List) {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, bar.position);
            // Rotamos en Y (Poste vertical)
            model = glm::rotate(model, glm::radians(bar.rotation.y), glm::vec3(0, 1, 0));
            // Rotamos en X (Inclinación adelante/atrás)
            model = glm::rotate(model, glm::radians(bar.rotation.x), glm::vec3(1, 0, 0));
            // Rotamos en Z (Inclinación lateral, como las rampas)
            model = glm::rotate(model, glm::radians(bar.rotation.z), glm::vec3(0, 0, 1));
            model = glm::scale(model, bar.scale); // Escala independiente
            glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
            barricade2Model->Draw(shader);
        }
 }

void Scene::DrawOilBarrels(Shader& shader) {
    for (const auto& barrel : oilBarrelsList) {
        glm::mat4 model = glm::mat4(1.0f);

        // 1. Traslación
        model = glm::translate(model, barrel.position);

        // 2. Rotación en 3D (Y -> X -> Z)
        model = glm::rotate(model, glm::radians(barrel.rotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(barrel.rotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(barrel.rotation.z), glm::vec3(0, 0, 1));

        // 3. Escala
        model = glm::scale(model, barrel.scale);

        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        oilBarrelModel->Draw(shader);
    }
}

void Scene::DrawPeach(Shader& shader) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, this->peachPos);
    model = glm::rotate(model, glm::radians(this->peachRotation), glm::vec3(0, 1, 0));
    model = glm::scale(model, glm::vec3(0.05f)); // Escala similar a Mario

    glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
    peachModel->Draw(shader);
}