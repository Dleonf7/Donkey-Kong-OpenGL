#include "Scene.h"
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Scene::Scene()
    : girderModel(nullptr), marioModel(nullptr), baseModel(nullptr), barrelModel(nullptr)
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

}

void Scene::Init()
{
    // Carga de modelos
    
    //girderModel = new Model((char*)"Models/Girder/source/H_Beam_textura.obj");
    //std::cout << "Modelo de viga cargado." << std::endl;

    girderModel = new Model((char*)"Models/Rampa/source/Rampa_Textura.obj");
    std::cout << "Modelo de viga cargado." << std::endl;

    marioModel = new Model((char*)"Models/Mario/source/Mario_Textura.obj");
    std::cout << "Modelo de Mario cargado." << std::endl;

    marioPos = glm::vec3(0.0f, -1.3f, 0.0f); // Posición inicial original
    marioRotation = 0.0f; // Empezamos mirando hacia adelante
    marioSpeed = 5.0f; // Velocidad de movimiento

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
    
    // --- CONFIGURACIÓN DEL NIVEL 25M (ZIGZAG) ---
    //definimos las plataformas principales siguiendo el diseño original

    // 1. base inferior (plataforma estable)
    levelGirders.push_back({ 
    glm::vec3(-9.0f, -1.6f, 6.0f),    // Posicion (x,y,z)
    glm::vec3(0.0f, 90.0f, 0.0f),    //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(0.3f, 0.3f, 1.0f) });   //Scale (x,y,z)

    // 2. primera rampa (inclinada hacia la derecha)
    levelGirders.push_back({
    glm::vec3(2.0f, -1.6f, 6.0f),     // Posicion (x,y,z)
    glm::vec3(-4.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(0.3f, 0.3f, 0.6f) });   //Scale (x,y,z)

    // 3. segunda rampa (inclinada hacia la izquierda)
    levelGirders.push_back({
    glm::vec3(-7.85f, 0.6f, 5.8f),     // Posicion (x,y,z)
    glm::vec3(6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(0.3f, 0.3f, 1.5f) });   //Scale (x,y,z)

    // 4. tercera rampa (inclinada hacia la derecha)
    levelGirders.push_back({
    glm::vec3(-7.85f, 0.6f, 5.3f),     // Posicion (x,y,z)
    glm::vec3(-6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(0.3f, 0.3f, 1.5f) });   //Scale (x,y,z)

    // 5. plataforma superior (donde está donkey kong)
    //levelgirders.push_back({ glm::vec3(-4.0f, 4.6f, 0.0f), 0.0f, glm::vec3(6.0f, 0.3f, 1.0f) });
    levelGirders.push_back({
    glm::vec3(-7.85f, 4.1f, 5.1f),     // Posicion (x,y,z)
    glm::vec3(6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(0.3f, 0.3f, 1.5f) });   //Scale (x,y,z)

    //levelgirders.push_back({ glm::vec3(2.0f, 3.0f, 4.0f), 0.0f, glm::vec3(0.3f, 0.3f, 0.3f) });
    levelGirders.push_back({
    glm::vec3(-7.85f, 4.1f, 4.9f),     // Posicion (x,y,z)
    glm::vec3(-6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(0.3f, 0.3f, 1.5f) });   //Scale (x,y,z)

    //levelgirders.push_back({ glm::vec3(2.0f, 3.0f, 4.0f), 0.0f, glm::vec3(0.3f, 0.3f, 0.3f) });
    levelGirders.push_back({
    glm::vec3(-7.85f, 5.8f, 4.7f),     // Posicion (x,y,z)
    glm::vec3(0.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(0.3f, 0.3f, 1.5f) });   //Scale (x,y,z)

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

//void Scene::DrawBase(Shader& shader, GLuint cubeVAO)
//{
//    glm::mat4 model(1.0f);
//    model = glm::translate(model, glm::vec3(0.0f, -2.0f, 0.0f));
//    model = glm::scale(model, glm::vec3(10.0f, 0.5f, 6.0f));
//
//    glUniformMatrix4fv(
//        glGetUniformLocation(shader.Program, "model"),
//        1,
//        GL_FALSE,
//        glm::value_ptr(model)
//    );
//
//    glBindVertexArray(cubeVAO);
//    glDrawArrays(GL_TRIANGLES, 0, 36);
//    glBindVertexArray(0);
//}

//void Scene::DrawBase(Shader& shader) // Ya no es necesario pasar el GLuint cubeVAO
//{
//    glm::mat4 model(1.0f);
//
//    // Mantenemos la posición original por debajo del centro
//    model = glm::translate(model, glm::vec3(0.0f, -2.0f, 0.0f));
//
//    // Mantenemos el escalado para que sea una plataforma ancha
//    model = glm::scale(model, glm::vec3(200.0f, 10.0f, 10.0f));
//
//    glUniformMatrix4fv(
//        glGetUniformLocation(shader.Program, "model"),
//        1,
//        GL_FALSE,
//        glm::value_ptr(model)
//    );
//
// 
//}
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
//Dibuja mario estatico
// 
//void Scene::DrawMario(Shader& shader)
//{
//    glm::mat4 model(1.0f);
//
//    // Posición inicial de prueba sobre la plataforma base
//    model = glm::translate(model, glm::vec3(0.0f, -1.3f, 0.0f));
//
//    // Escala del personaje
//    model = glm::scale(model, glm::vec3(0.05f, 0.05f, 0.05f));
//
//    glUniformMatrix4fv(
//        glGetUniformLocation(shader.Program, "model"),
//        1,
//        GL_FALSE,
//        glm::value_ptr(model)
//    );
//
//    marioModel->Draw(shader);
//}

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

//void Scene::DrawBarrel(Shader& shader)
//{
//    // Recorremos todos los barriles guardados en el vector
//    for (const auto& barrel : levelBarrels)
//    {
//        glm::mat4 model = glm::mat4(1.0f);
//
//        // 1. Traslación según la posición del vector
//        model = glm::translate(model, barrel.position);
//
//        // 2. Rotación (opcional, por si quieres que roten sobre su eje)
//        model = glm::rotate(model, glm::radians(barrel.rotationY), glm::vec3(0.0f, 1.0f, 0.0f));
//
//        // 3. Escala según el vector
//        //model = glm::scale(model, barrel.scale);
//        // OPCIÓN B: Forzar un tamaño fijo para todos (ejemplo: 0.2f)
//         model = glm::scale(model, glm::vec3(0.5f, 0.5f, 0.5f));
//        glUniformMatrix4fv(
//            glGetUniformLocation(shader.Program, "model"),
//            1,
//            GL_FALSE,
//            glm::value_ptr(model)
//        );
//
//        barrelModel->Draw(shader);
//    }
//}

//void Scene::DrawBarrel(Shader& shader) {
//    for (const auto& barrel : levelBarrels) {
//        glm::mat4 model = glm::mat4(1.0f);
//
//        // 1. TRASLACIÓN: Lo movemos a su posición en el mundo
//        model = glm::translate(model, barrel.position);
//
//        // 2. ROTACIÓN DE ANIMACIÓN (Rodar): 
//        // Si el barril se mueve en X, debe rotar sobre el eje Z o X 
//        // para parecer una llanta. Prueba con (0, 0, 1) primero.
//        model = glm::rotate(model, glm::radians(barrelRotation), glm::vec3(0.0f, 0.0f, 1.0f));
//
//        // 3. ORIENTACIÓN INICIAL: 
//        // Si el barril sale "parado", añade esta línea para acostarlo 90 grados
//        // antes de que empiece a rodar.
//        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
//
//        // 4. ESCALA
//        model = glm::scale(model, glm::vec3(0.5f, 0.5f, 0.5f));
//
//        glUniformMatrix4fv(glGetUniformLocation(shader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
//        barrelModel->Draw(shader);
//    }
//}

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
    float moveSpeed = 3.5f;    // Velocidad hacia la derecha
    float rampAngle = -6.0f;   // Ángulo negativo para bajar hacia la derecha
    float startX = -8.0f;     // Punto de inicio en X
    float startY = 0.9f;       // Altura inicial (punto más alto)

    // Rotación visual: Para rodar a la DERECHA, la rotación debe ser NEGATIVA
    barrelRotation += 400.0f * dt;

    for (auto& barrel : levelBarrels) {
        // 1. Avanzar hacia la DERECHA (sumar a X)
        barrel.position.x += moveSpeed * dt;

        // 2. Calcular Y para que baje por la pendiente:
        // Como X aumenta, (x - startX) es positivo. Al multiplicarlo por tan(-6°), Y disminuye.
        float deltaX = barrel.position.x - startX;
        barrel.position.y = startY + tan(glm::radians(rampAngle)) * deltaX;

        // 3. Reiniciar cuando llegue al final derecho de la viga
        if (barrel.position.x > 4.0f) {
            barrel.position.x = startX;
            barrel.position.y = startY;
        }
    }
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