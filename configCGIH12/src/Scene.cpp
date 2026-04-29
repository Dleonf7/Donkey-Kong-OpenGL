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

}

void Scene::Init()
{
    // Carga de modelos
    girderModel = new Model((char*)"Models/Girder/source/H_Beam_textura.obj");
    std::cout << "Modelo de viga cargado." << std::endl;

    marioModel = new Model((char*)"Models/Mario/source/Mario_Textura.obj");
    std::cout << "Modelo de Mario cargado." << std::endl;

    // Carga del modelo de concreto usando la ruta relativa de las carpetas
    baseModel = new Model((char*)"Models/Concreto/source/concreto_Textura.obj");
    std::cout << "Modelo de base de concreto cargado." << std::endl;

    //Barril objeto
    barrelModel = new Model((char*)"Models/Barril/source/Barril_Textura.obj");
    std::cout << "Modelo de barril cargado." << std::endl;

    // --- POSICIONES DE LOS BARRILES ---
    // Barril 1 (Base)
    levelBarrels.push_back({ glm::vec3(3.5f, -1.3f, 0.0f), 0.0f, glm::vec3(0.2f, 0.2f, 0.2f) });
    // Barril 2 (Al lado)
    levelBarrels.push_back({ glm::vec3(2.5f, -1.8f, 0.0f), 0.0f, glm::vec3(0.05f, 0.05f, 0.05f) });
    // Barril 3 (Arriba de los dos anteriores)
    levelBarrels.push_back({ glm::vec3(2.25f, -1.3f, 0.0f), 0.0f, glm::vec3(0.05f, 0.05f, 0.05f) });


    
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
    glm::vec3(-8.0f, 0.6f, 5.3f),     // Posicion (x,y,z)
    glm::vec3(6.0f, 90.0f, 0.0f),     //Rotacion (x,y,z) glm::vec3(0.0f, 90.0f, 0.0f),
    glm::vec3(0.3f, 0.3f, 1.5f) });   //Scale (x,y,z)

    // 4. tercera rampa (inclinada hacia la derecha)
    //levelgirders.push_back({ glm::vec3(-1.0f, 3.0f, 0.0f), 5.0f, glm::vec3(12.0f, 0.3f, 1.0f) });

    // 5. plataforma superior (donde está donkey kong)
    //levelgirders.push_back({ glm::vec3(-4.0f, 4.6f, 0.0f), 0.0f, glm::vec3(6.0f, 0.3f, 1.0f) });

    //levelgirders.push_back({ glm::vec3(2.0f, 3.0f, 4.0f), 0.0f, glm::vec3(0.3f, 0.3f, 0.3f) }); 

}

void Scene::Update(float dt)
{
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

void Scene::DrawMario(Shader& shader)
{
    glm::mat4 model(1.0f);

    // Posición inicial de prueba sobre la plataforma base
    model = glm::translate(model, glm::vec3(0.0f, -1.3f, 0.0f));

    // Escala del personaje
    model = glm::scale(model, glm::vec3(0.05f, 0.05f, 0.05f));

    glUniformMatrix4fv(
        glGetUniformLocation(shader.Program, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    marioModel->Draw(shader);
}

void Scene::DrawBarrel(Shader& shader)
{
    // Recorremos todos los barriles guardados en el vector
    for (const auto& barrel : levelBarrels)
    {
        glm::mat4 model = glm::mat4(1.0f);

        // 1. Traslación según la posición del vector
        model = glm::translate(model, barrel.position);

        // 2. Rotación (opcional, por si quieres que roten sobre su eje)
        model = glm::rotate(model, glm::radians(barrel.rotationY), glm::vec3(0.0f, 1.0f, 0.0f));

        // 3. Escala según el vector
        //model = glm::scale(model, barrel.scale);
        // OPCIÓN B: Forzar un tamaño fijo para todos (ejemplo: 0.2f)
         model = glm::scale(model, glm::vec3(0.5f, 0.5f, 0.5f));
        glUniformMatrix4fv(
            glGetUniformLocation(shader.Program, "model"),
            1,
            GL_FALSE,
            glm::value_ptr(model)
        );

        barrelModel->Draw(shader);
    }
}
