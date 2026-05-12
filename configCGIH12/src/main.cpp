// Std. Includes
#include <string>
#include <iostream>

// GLEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

// GL includes
#include "Shader.h"
#include "Camera.h"
#include "Model.h"
#include "Scene.h"

// GLM Mathematics
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Other Libs
#include "SOIL2/SOIL2.h"
#include "stb_image.h"

// Properties
const GLuint WIDTH = 1200, HEIGHT = 720;
int SCREEN_WIDTH, SCREEN_HEIGHT;

// Function prototypes
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement();

// Camera
Camera camera(glm::vec3(0.0f, 2.0f, 8.0f));
bool keys[1024];
Scene scene;

GLfloat lastX = 640, lastY = 360;
bool firstMouse = true;
//Camara tercera persona
//bool thirdPerson = false;
int cameraMode = 0; // 0: Libre, 1: Tercera Persona, 2: Primera Persona

glm::vec3 tpOffset(0.0f, 0.8f, 1.5f); // Distancia de la cámara respecto a Mario (0.0f, 1.2f, 2.5f)


// Light attributes
glm::vec3 lightPos(2.0f, 3.0f, 4.0f);
glm::vec3 lightPos2(-2.0f, 2.0f, 2.0f);
float movelightPos = 0.0f;
float movelightPos2 = 0.0f;

GLfloat deltaTime = 0.0f;
GLfloat lastFrame = 0.0f;

float rot = 0.0f;
bool activanim = false;

int main()
{
    // Init GLFW
    glfwInit();

    // Set all the required options for GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    // Create a GLFWwindow object
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Donkey Kong - Escena Base", nullptr, nullptr);
    if (nullptr == window)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwGetFramebufferSize(window, &SCREEN_WIDTH, &SCREEN_HEIGHT);

    // Set the required callback functions
    glfwSetKeyCallback(window, KeyCallback);
    glfwSetCursorPosCallback(window, MouseCallback);

    // GLFW Options
    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Set this to true so GLEW knows to use a modern approach
    glewExperimental = GL_TRUE;

    // Initialize GLEW
    if (GLEW_OK != glewInit())
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    // Define the viewport dimensions
    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    // OpenGL options
    glEnable(GL_DEPTH_TEST);

    // Setup and compile shaders
    Shader lampshader("Shader/lamp.vs", "Shader/lamp.frag");
    Shader lightingShader("Shader/lighting.vs", "Shader/lighting.frag");
    Shader modelShader("Shader/modelLoading.vs", "Shader/modelLoading.frag");

    //SkyBox --------------------------------------------------------------------------------------------------------

    //// 1. Configurar Shaders del Skybox
    //Shader skyboxShader("Shader/skybox.vs", "Shader/skybox.frag");

    //// 2. Carga del archivo HDR con ruta relativa
    //stbi_set_flip_vertically_on_load(true);
    //int width, height, nrComponents;

    //// Usamos la ruta relativa hacia tu carpeta SkyBox
    //float* data = stbi_loadf("SkyBox/blue_lagoon_night_2k.hdr", &width, &height, &nrComponents, 0);
    //unsigned int hdrTexture;

    //if (data)
    //{
    //    glGenTextures(1, &hdrTexture);
    //    glBindTexture(GL_TEXTURE_2D, hdrTexture);

    //    // Cargamos los datos en formato flotante (RGB16F) para mantener el rango dinámico
    //    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, data);

    //    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    //    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    //    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    //    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //    stbi_image_free(data);
    //    std::cout << "Skybox HDR cargado con exito desde la carpeta relativa SkyBox." << std::endl;
    //}
    //else
    //{
    //    std::cout << "Fallo al cargar HDR. Verifica que el archivo este en: SkyBox/blue_lagoon_night_2k.hdr" << std::endl;
    //}
    //SKYBOX -----------------------------------------------------------------------------------------------------------------------
    
    // Create scene
  
    scene.Init();

    // Projection matrix
    glm::mat4 projection = glm::perspective(
        camera.GetZoom(),
        (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT,
        0.1f,
        100.0f
    );

    // Cube vertices with normals
    float vertices[] = {
        // Back face
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

        // Front face
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

        // Left face
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

        // Right face
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

         // Bottom face
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
          0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
         -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

         // Top face
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
          0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
         -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
    };

    // Cube VAO and VBO
    GLuint VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);

    // Normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // Game loop
    while (!glfwWindowShouldClose(window))
    {
        // Set frame time
        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Check and call events
        glfwPollEvents();
        DoMovement();
        scene.Update(deltaTime);

    // ---------------------------------------------------------
    // LÓGICA DE CÁMARA EN TERCERA PERSONA
    // ---------------------------------------------------------
        //if (thirdPerson) {

        //    // 1. Definimos el offset base (Atrás y arriba de Mario cuando su rotación es 0)
        //    glm::vec3 baseOffset(0.0f, 0.5f, -1.0f);   //0.0f, 1.2f, 2.5f original

        //    // 2. Creamos una matriz de rotación basada en el giro actual de Mario
        //    glm::mat4 rotationMat = glm::rotate(glm::mat4(1.0f), glm::radians(scene.marioRotation), glm::vec3(0.0f, 1.0f, 0.0f));

        //    // 3. Aplicamos la rotación al offset para que la cámara "orbite" a Mario
        //    glm::vec3 rotatedOffset = glm::vec3(rotationMat * glm::vec4(baseOffset, 1.0f));

        //    // 4. Actualizamos la posición física de la cámara[cite: 6]
        //    camera.position = scene.marioPos + rotatedOffset;

        //    // 5. Sincronizamos la dirección de la cámara con el giro de Mario
        //    // -90 es el ángulo por defecto para mirar hacia adelante en Z negativa
        //    camera.yaw = 90.0f - scene.marioRotation;
        //    camera.pitch = -15.0f; // Inclinación ligera hacia abajo para ver la viga[cite: 6]

        //    // 6. ¡IMPORTANTE! Refrescamos los vectores de la cámara con los nuevos ángulos[cite: 6]
        //    camera.updateCameraVectors();
        //}

        // ---------------------------------------------------------
// LÓGICA DE CÁMARAS (MODOS 1 Y 2)
// ---------------------------------------------------------
        if (cameraMode == 1) { // TERCERA PERSONA
            glm::vec3 baseOffset(0.0f, 0.5f, -1.0f);
            glm::mat4 rotationMat = glm::rotate(glm::mat4(1.0f), glm::radians(scene.marioRotation), glm::vec3(0.0f, 1.0f, 0.0f));
            glm::vec3 rotatedOffset = glm::vec3(rotationMat * glm::vec4(baseOffset, 1.0f));

            camera.position = scene.marioPos + rotatedOffset;
            camera.yaw = 90.0f - scene.marioRotation;
            camera.pitch = -15.0f; // Mirar un poco hacia abajo
            camera.updateCameraVectors();
        }
        else if (cameraMode == 2) { // PRIMERA PERSONA
            // 1. Posicionamos la cámara justo en la cabeza de Mario
            // El offset (0.0, 0.8, 0.1) pone la cámara a la altura de los ojos y ligeramente al frente
            glm::vec3 headOffset(0.0f, 0.8f, 0.1f);

            // 2. Rotamos el offset según hacia donde mira Mario
            glm::mat4 rotationMat = glm::rotate(glm::mat4(1.0f), glm::radians(scene.marioRotation), glm::vec3(0.0f, 1.0f, 0.0f));
            glm::vec3 rotatedOffset = glm::vec3(rotationMat * glm::vec4(headOffset, 1.0f));

            camera.position = scene.marioPos + rotatedOffset;

            // 3. Sincronizamos la vista con la rotación de Mario
            camera.yaw = 90.0f - scene.marioRotation;
            camera.pitch = 0.0f; // Mirar recto hacia adelante
            camera.updateCameraVectors();
        }



        // Clear the buffers
        glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Update projection in case zoom changes
        projection = glm::perspective(
            camera.GetZoom(),
            (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT,
            0.1f,
            100.0f
        );

        glm::mat4 view = camera.GetViewMatrix();

        // -----------------------------
        // Lighting shader
        // -----------------------------
        lightingShader.Use();

        // Light positions
        GLint lightPosLoc = glGetUniformLocation(lightingShader.Program, "light.position");
        GLint viewPosLoc = glGetUniformLocation(lightingShader.Program, "viewPos");
        GLint lightPosLoc2 = glGetUniformLocation(lightingShader.Program, "light2.position");

        glUniform3f(lightPosLoc,
            lightPos.x + movelightPos,
            lightPos.y + movelightPos,
            lightPos.z + movelightPos);

        glUniform3f(viewPosLoc,
            camera.GetPosition().x,
            camera.GetPosition().y,
            camera.GetPosition().z);

        glUniform3f(lightPosLoc2,
            lightPos2.x + movelightPos2,
            lightPos2.y + movelightPos2,
            lightPos2.z + movelightPos2);

        // Light properties
        glUniform3f(glGetUniformLocation(lightingShader.Program, "light.ambient"), 0.25f, 0.25f, 0.25f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "light.diffuse"), 0.85f, 0.75f, 0.55f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "light.specular"), 0.3f, 0.3f, 0.3f);

        glUniform3f(glGetUniformLocation(lightingShader.Program, "light2.ambient"), 0.1f, 0.1f, 0.15f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "light2.diffuse"), 0.5f, 0.5f, 0.8f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "light2.specular"), 0.2f, 0.2f, 0.2f);

        // View and projection
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));

        // Material properties
        glUniform3f(glGetUniformLocation(lightingShader.Program, "material.ambient"), 0.65f, 0.65f, 0.65f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0.75f, 0.75f, 0.75f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "material.specular"), 0.25f, 0.25f, 0.25f);
        glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 8.0f);

        // Draw scene
        //scene.RenderBase(lightingShader);

        modelShader.Use();

        //Viga y mario 
        glUniformMatrix4fv(glGetUniformLocation(modelShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(modelShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));

        scene.RenderBase(modelShader);
        scene.RenderGirder(modelShader);
        scene.RenderMario(modelShader);
        scene.RenderBarrel(modelShader);
        scene.RenderEstructura(modelShader);
        scene.DrawDonkeyKong(modelShader);
        scene.RenderLadder(modelShader);
        scene.RenderBarricades(modelShader);
        scene.RenderOilBarrels(modelShader);
        scene.RenderPeach(modelShader);

        //// --------------------------
        //// SKYBOX 
        //// --------------------------
        //// --- BLOQUE DEL SKYBOX CORREGIDO ---
        //glDepthFunc(GL_LEQUAL);  // 1. Permitir que el fondo se dibuje en la profundidad máxima
        //skyboxShader.Use();

        //// Pasamos matrices (asegúrate de quitar la traslación de la cámara para el fondo)
        //glm::mat4 viewSky = glm::mat4(glm::mat3(camera.GetViewMatrix()));
        //glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(viewSky));
        //glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        //// Dibujo
        //glBindVertexArray(VAO);
        //glActiveTexture(GL_TEXTURE0);        // Usamos la unidad 0
        //glBindTexture(GL_TEXTURE_2D, hdrTexture);
        //glDrawArrays(GL_TRIANGLES, 0, 36);

        //// --- LIMPIEZA (ESTO EVITA QUE AFECTE A MARIO) ---
        //glActiveTexture(GL_TEXTURE0);       // Asegurarnos de limpiar la unidad 0
        //glBindTexture(GL_TEXTURE_2D, 0);     // <--- IMPORTANTE: DESVINCULAR LA TEXTURA HDR
        //glBindVertexArray(0);                // Limpiar VAO
        //glDepthFunc(GL_LESS);                // Regresar al modo normal de profundidad        // <--- IMPORTANTE: Regresamos al modo normal de profundidad
        //// ------------------------------------------------

        // -----------------------------
        // Lamp shader
        // -----------------------------
        lampshader.Use();
        glUniformMatrix4fv(glGetUniformLocation(lampshader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(lampshader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, lightPos + movelightPos);
        model = glm::scale(model, glm::vec3(0.2f));
        glUniformMatrix4fv(glGetUniformLocation(lampshader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        model = glm::mat4(1.0f);
        model = glm::translate(model, lightPos2 + movelightPos2);
        model = glm::scale(model, glm::vec3(0.2f));
        glUniformMatrix4fv(glGetUniformLocation(lampshader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glBindVertexArray(0);

        // Swap the buffers
        glfwSwapBuffers(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glfwTerminate();
    return 0;
}

// Moves/alters the camera positions based on user input
void DoMovement()
{
    //// Camera controls
    //if (keys[GLFW_KEY_W] || keys[GLFW_KEY_UP])
    //{
    //    camera.ProcessKeyboard(FORWARD, deltaTime);
    //}

    //if (keys[GLFW_KEY_S] || keys[GLFW_KEY_DOWN])
    //{
    //    camera.ProcessKeyboard(BACKWARD, deltaTime);
    //}

    //if (keys[GLFW_KEY_A] || keys[GLFW_KEY_LEFT])
    //{
    //    camera.ProcessKeyboard(LEFT, deltaTime);
    //}

    //if (keys[GLFW_KEY_D] || keys[GLFW_KEY_RIGHT])
    //{
    //    camera.ProcessKeyboard(RIGHT, deltaTime);
    //}

    if (activanim)
    {
        if (rot > -90.0f)
            rot -= 0.1f;
    }

    // MOVIMIENTO DE MARIO (WSAD + U/P para eje Y)
    if (keys[GLFW_KEY_S]) scene.marioPos.z -= scene.marioSpeed * deltaTime;
    if (keys[GLFW_KEY_W]) scene.marioPos.z += scene.marioSpeed * deltaTime;
    if (keys[GLFW_KEY_D]) scene.marioPos.x -= scene.marioSpeed * deltaTime;
    if (keys[GLFW_KEY_A]) scene.marioPos.x += scene.marioSpeed * deltaTime;
    if (keys[GLFW_KEY_U]) scene.marioPos.y += scene.marioSpeed * deltaTime; // Levitación
    if (keys[GLFW_KEY_P]) scene.marioPos.y -= scene.marioSpeed * deltaTime; // Descenso
    // ROTACIÓN DE MARIO (Teclas 1 y 2)
    if (keys[GLFW_KEY_1]) scene.marioRotation += 150.0f * deltaTime; // Gira izquierda
    if (keys[GLFW_KEY_2]) scene.marioRotation -= 150.0f * deltaTime; // Gira derecha

    // CONTROL DE CÁMARA LIBRE (Solo si no estamos en tercera persona)
    //if (!thirdPerson) {
    //    if (keys[GLFW_KEY_UP])    camera.ProcessKeyboard(FORWARD, deltaTime);
    //    if (keys[GLFW_KEY_DOWN])  camera.ProcessKeyboard(BACKWARD, deltaTime);
    //    if (keys[GLFW_KEY_LEFT])  camera.ProcessKeyboard(LEFT, deltaTime);
    //    if (keys[GLFW_KEY_RIGHT]) camera.ProcessKeyboard(RIGHT, deltaTime);
    //}

    
    // CONTROL DE CÁMARA LIBRE (Solo si cameraMode es 0)
    if (cameraMode == 0) {
        if (keys[GLFW_KEY_UP])    camera.ProcessKeyboard(FORWARD, deltaTime);
        if (keys[GLFW_KEY_DOWN])  camera.ProcessKeyboard(BACKWARD, deltaTime);
        if (keys[GLFW_KEY_LEFT])  camera.ProcessKeyboard(LEFT, deltaTime);
        if (keys[GLFW_KEY_RIGHT]) camera.ProcessKeyboard(RIGHT, deltaTime);
    }


    //PEACH
    // Mover Peach (I, K, J, L)

    if (keys[GLFW_KEY_I]) scene.peachPos.z -= 5.0f * deltaTime;
    if (keys[GLFW_KEY_K]) scene.peachPos.z += 5.0f * deltaTime;
    if (keys[GLFW_KEY_J]) scene.peachPos.x -= 5.0f * deltaTime;
    if (keys[GLFW_KEY_L]) scene.peachPos.x += 5.0f * deltaTime;
    
    //PEACH

}

// Is called whenever a key is pressed/released via GLFW
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
    if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
    {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }

    if (key >= 0 && key < 1024)
    {
        if (action == GLFW_PRESS)
        {
            keys[key] = true;
        }
        else if (action == GLFW_RELEASE)
        {
            keys[key] = false;
        }
    }

    if (keys[GLFW_KEY_O])
    {
        movelightPos += 0.1f;
    }

    if (keys[GLFW_KEY_L])
    {
        movelightPos -= 0.1f;
    }

    if (keys[GLFW_KEY_I])
    {
        movelightPos2 += 0.1f;
    }

    if (keys[GLFW_KEY_K])
    {
        movelightPos2 -= 0.1f;
    }
    //PEACH
    if (key == GLFW_KEY_M && action == GLFW_PRESS) {
        scene.SavePeachFrame(); // Graba punto actual con 'M'
    }

    if (key == GLFW_KEY_ENTER && action == GLFW_PRESS) {
        scene.PlayPeachAnimation(); // Reproduce con 'ENTER' para no chocar con 'P'
    }

    if (key == GLFW_KEY_BACKSPACE && action == GLFW_PRESS) {
        scene.ResetPeachFrames();
    }

    //PEACH
    
    //Camara en tercera persona
    
    //if (key == GLFW_KEY_C && action == GLFW_PRESS) {
    //    thirdPerson = !thirdPerson;
    //    std::cout << (thirdPerson ? "Modo: Tercera Persona" : "Modo: Camara Libre") << std::endl;
    //}

    //if (key >= 0 && key < 1024) {
    //    if (action == GLFW_PRESS) keys[key] = true;
    //    else if (action == GLFW_RELEASE) keys[key] = false;
    //}

    if (key == GLFW_KEY_C && action == GLFW_PRESS) {
        cameraMode = (cameraMode + 1) % 3; // Cicla entre 0, 1 y 2

        if (cameraMode == 0) std::cout << "Modo: Camara Libre" << std::endl;
        else if (cameraMode == 1) std::cout << "Modo: Tercera Persona" << std::endl;
        else if (cameraMode == 2) std::cout << "Modo: Primera Persona" << std::endl;
    }
}



void MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
    if (firstMouse)
    {
        lastX = (GLfloat)xPos;
        lastY = (GLfloat)yPos;
        firstMouse = false;
    }

    GLfloat xOffset = (GLfloat)xPos - lastX;
    GLfloat yOffset = lastY - (GLfloat)yPos;

    lastX = (GLfloat)xPos;
    lastY = (GLfloat)yPos;

    camera.ProcessMouseMovement(xOffset, yOffset);
}
