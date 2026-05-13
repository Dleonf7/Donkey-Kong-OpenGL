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

//Camaras en diferentes vistas
int cameraMode = 0;

glm::vec3 tpOffset(0.0f, 0.8f, 1.5f);

// Variables para luces móviles
GLfloat movelightPos = 0.0f;
GLfloat movelightPos2 = 0.0f;

int main()
{
    std::cout << "[INFO] Iniciando programa..." << std::endl;
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Mario Night Scene", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    glfwSetKeyCallback(window, KeyCallback);
    glfwSetCursorPosCallback(window, MouseCallback);

    // Dejo el cursor libre durante la carga para que no sientas que se trabó tu PC
    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); 

    glewExperimental = GL_TRUE;
    glewInit();

    glViewport(0, 0, WIDTH, HEIGHT);
    glEnable(GL_DEPTH_TEST);

    std::cout << "[INFO] Compilando Shaders (Rutas Originales)..." << std::endl;
    // ========================================================
    // RUTAS ORIGINALES: Los lee sueltos desde la carpeta actual
    Shader lightingShader("Shader/lighting.vs", "Shader/lighting.frag");
    Shader skyboxShader("Shader/skybox.vs", "Shader/skybox.frag");
    // ========================================================

    std::cout << "[INFO] Empezando a cargar modelos pesados..." << std::endl;
    std::cout << "[ALERTA] LA PANTALLA SE PONDRA BLANCA. NO DES CLIC, SOLO ESPERA UNOS 40 SEGUNDOS..." << std::endl;

    scene.Init(); // Aquí es donde se tarda mucho leyendo los .obj

    std::cout << "[INFO] ¡Modelos cargados con éxito!" << std::endl;

    std::cout << "[INFO] Cargando textura de cielo nocturno..." << std::endl;
    GLuint skyboxTexture;
    glGenTextures(1, &skyboxTexture);
    glBindTexture(GL_TEXTURE_2D, skyboxTexture);

    int w, h, ch;
    unsigned char* data = SOIL_load_image("SkyBox/fondo.png", &w, &h, &ch, SOIL_LOAD_AUTO);
    if (data) {
        std::cout << "[INFO] Imagen cargada correctamente." << std::endl;
        GLenum format = (ch == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        SOIL_free_image_data(data);
    }
    else {
        std::cout << "[ERROR] No se pudo encontrar SkyBox/fondo.png" << std::endl;
    }

    float skyboxVertices[] = {
        -1.0f,  1.0f, -1.0f,  -1.0f, -1.0f, -1.0f,   1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,   1.0f,  1.0f, -1.0f,  -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,  -1.0f, -1.0f, -1.0f,  -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,  -1.0f,  1.0f,  1.0f,  -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,   1.0f, -1.0f,  1.0f,   1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,   1.0f,  1.0f, -1.0f,   1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,  -1.0f,  1.0f,  1.0f,   1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,   1.0f, -1.0f,  1.0f,  -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,   1.0f,  1.0f, -1.0f,   1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,  -1.0f,  1.0f,  1.0f,  -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,  -1.0f, -1.0f,  1.0f,   1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,  -1.0f, -1.0f,  1.0f,   1.0f, -1.0f,  1.0f
    };
    GLuint skyVAO, skyVBO;
    glGenVertexArrays(1, &skyVAO);
    glGenBuffers(1, &skyVBO);
    glBindVertexArray(skyVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    std::cout << "[INFO] TODO LISTO. Entrando al entorno 3D..." << std::endl;

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        DoMovement();

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(camera.zoom, (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();

        lightingShader.Use();
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniform3f(glGetUniformLocation(lightingShader.Program, "viewPos"), camera.position.x, camera.position.y, camera.position.z);

        glUniform3f(glGetUniformLocation(lightingShader.Program, "light.position"), 0.0f, 10.0f, 0.0f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "light.ambient"), 0.2f, 0.2f, 0.3f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "light.diffuse"), 0.5f, 0.5f, 0.6f);
        glUniform3f(glGetUniformLocation(lightingShader.Program, "light.specular"), 1.0f, 1.0f, 1.0f);

        scene.RenderGirder(lightingShader);
        scene.DrawMario(lightingShader);
        scene.DrawPeach(lightingShader);
        scene.RenderBase(lightingShader);

        glDepthFunc(GL_LEQUAL);
        skyboxShader.Use();
        glUniform1i(glGetUniformLocation(skyboxShader.Program, "skybox"), 0);
        glm::mat4 skyView = glm::mat4(glm::mat3(camera.GetViewMatrix()));
        glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(skyView));
        glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        glBindVertexArray(skyVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, skyboxTexture);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &skyVAO);
    glDeleteBuffers(1, &skyVBO);
    glfwTerminate();
    return 0;
}

void DoMovement()
{
    if (keys[GLFW_KEY_W]) camera.ProcessKeyboard(FORWARD, 0.1f);
    if (keys[GLFW_KEY_S]) camera.ProcessKeyboard(BACKWARD, 0.1f);
    if (keys[GLFW_KEY_A]) camera.ProcessKeyboard(LEFT, 0.1f);
    if (keys[GLFW_KEY_D]) camera.ProcessKeyboard(RIGHT, 0.1f);

    if (keys[GLFW_KEY_UP])    scene.marioPos.z -= 0.1f;
    if (keys[GLFW_KEY_DOWN])  scene.marioPos.z += 0.1f;
    if (keys[GLFW_KEY_LEFT])  scene.marioPos.x -= 0.1f;
    if (keys[GLFW_KEY_RIGHT]) scene.marioPos.x += 0.1f;
}

void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);

    if (action == GLFW_PRESS) keys[key] = true;
    else if (action == GLFW_RELEASE) keys[key] = false;

    if (keys[GLFW_KEY_O]) movelightPos += 0.1f;
    if (keys[GLFW_KEY_L]) movelightPos -= 0.1f;
    if (keys[GLFW_KEY_I]) movelightPos2 += 0.1f;
    if (keys[GLFW_KEY_K]) movelightPos2 -= 0.1f;

    if (key == GLFW_KEY_M && action == GLFW_PRESS) scene.SavePeachFrame();
    if (key == GLFW_KEY_ENTER && action == GLFW_PRESS) scene.PlayPeachAnimation();
    if (key == GLFW_KEY_BACKSPACE && action == GLFW_PRESS) scene.ResetPeachFrames();

    if (key == GLFW_KEY_C && action == GLFW_PRESS) {
        cameraMode = (cameraMode + 1) % 3;
        if (cameraMode == 0) std::cout << "Modo: Camara Libre" << std::endl;
        else if (cameraMode == 1) std::cout << "Modo: Tercera Persona" << std::endl;
        else if (cameraMode == 2) std::cout << "Modo: Primera Persona" << std::endl;
    }
}

void MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
    if (firstMouse) {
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