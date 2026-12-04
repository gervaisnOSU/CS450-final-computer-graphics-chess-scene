// ============ Citations ============
// Sun object and texture and shading: OSU COE from exploration
// Ground object: OSU COE from exploration (lightly edited)
// Grass texture: https://www.magnific.com/free-vector/seamless-green-grass-pattern_13187581.htm#fromView=keyword&page=1&position=1&uuid=86b2c5df-c217-4321-b36d-0aa2f942922d&track=ais_hybrid&query=Seamless+grass+texture 
// Chess Pieces and Board: "Replica Lewis Chess Pieces on Chessboard" (https://skfb.ly/oRZSN) by Thomas Flynn is licensed under Creative Commons Attribution (http://creativecommons.org/licenses/by/4.0/).


#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>  // Basic include for GLM
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <SOIL2/SOIL2.h>  // For SOIL2
#include <iostream>
#include <iomanip>
#include <stack>
#include "object_ubo.hpp"
#include <windows.h>

Object sun;
Object ground;

Object board;
Object king;
Object queen;
Object bishop;
Object knight;
Object pawn;
Object castle;
Object bishop2;
Object knight2;
Object pawn2;
Object castle2;

GLuint cameraUBO = 0;
GLuint lightUBO = 0;

int windowWidth = 800;
int windowHeight = 600;
float aspect = (float)windowWidth / (float)windowHeight;

float yaw = -90.f;
float pitch = 0.0f;

float lastX = windowWidth / 2.0f;
float lastY = windowHeight / 2.0f;

bool firstMouse = true;
const float mouseSensitivity = 0.1f;

bool mouseLookEnabled = false;

bool paused = false;
double pauseStartTime = 0.0f;
double totalPausedTime = 0.0f;

glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraDirection = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float animationSpeedScaler = 1.0f;
float animationPhase = 0.0f;

glm::mat4 proj;

// UBO function declarations
void createUBOs();

void updateCameraUBO(
    GLuint cameraUBO,
    const glm::mat4& view,
    const glm::mat4& projection
);

void updateLightUBO(
    GLuint lightUBO,
    const Light& light,
    const glm::mat4& view
);

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // Avoid a divide-by-zero error if the window is minimized
    if (height == 0) {
        return;
    }

    // Update all our window size globals
    windowWidth = width;
    windowHeight = height;
    aspect = (float)width / (float)height;

    // Tell OpenGL the new dimensions
    glViewport(0, 0, width, height);

    //Calculate our new projection matrix
    proj = glm::perspective(
        glm::radians(45.0f),              // FOV
        aspect,                           // aspect ratio (hard-coded for now)
        0.1f,                             // near plane
        500.0f                            // far plane
    );
}

void togglePause() {
    if (!paused) {
        paused = true;
        std::cout << "PAUSED" << std::endl;
		pauseStartTime = glfwGetTime();
    }
    else {
        paused = false;
        std::cout << "UNPAUSED" << std::endl;
		totalPausedTime += glfwGetTime() - pauseStartTime;
    }
}

void destroyWindow(GLFWwindow* window) {
    glfwDestroyWindow(window);
    glfwTerminate();
}

void updateCameraDirection()
{
    cameraDirection.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraDirection.y = sin(glm::radians(pitch));
    cameraDirection.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraDirection = glm::normalize(cameraDirection);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        // Pressing P pauses the scene
        if (key == GLFW_KEY_P) {
            togglePause();
            std::cout << "P key pressed" << std::endl;
        }

        // Pressing Escape closes the window
        if (key == GLFW_KEY_ESCAPE) {
            glfwSetWindowShouldClose(window, true);
        }

        // Pressing M toggles the use of the mouse to look around
        if (key == GLFW_KEY_M) {
            mouseLookEnabled = !mouseLookEnabled;
            if (mouseLookEnabled) {
                std::cout << "Mouse-look: ENABLED" << std::endl;
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                firstMouse = true; // prevent jump when re-enabling
            }
            else {
                std::cout << "Mouse-look: DISABLED" << std::endl;
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            }
        }

        // Pressing Right Arrow increases animation speed scaler
        if (key == GLFW_KEY_RIGHT) {
            animationSpeedScaler += 0.1;
            std::cout << "Animation Speed: " << std::fixed << std::setprecision(1) << animationSpeedScaler << "x" << std::endl;

        }

        // Pressing Left Arrow reduces animation speed scaler
        if (key == GLFW_KEY_LEFT) {
            animationSpeedScaler -= 0.1;
            std::cout << "Animation Speed: " << std::fixed << std::setprecision(1) << animationSpeedScaler << "x" << std::endl;
        }

    }
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
	if (!mouseLookEnabled) {
        return;
    }
    
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;   // reversed
    lastX = xpos;
    lastY = ypos;

    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;

    yaw += xoffset;
    pitch += yoffset;

    // Constrain pitch
    if (pitch > 89.0f)  pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    updateCameraDirection();
}

void processInput(GLFWwindow* window)
{
    float cameraSpeed;

    // Increase Speed using shift key
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS) {
        cameraSpeed = 15.0f * deltaTime;
    }
    else {
        cameraSpeed = 8.0f * deltaTime;
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraDirection;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraDirection;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraDirection, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraDirection, cameraUp)) * cameraSpeed;

    // Flying Up and Down using Spacebar and Control keys
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        cameraPos += cameraSpeed * cameraUp;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS) {
        cameraPos -= cameraSpeed * cameraUp;
    }
}

void init(GLFWwindow* window) {

    if (!sun.init("sun.vert", "sun.frag", "Objects/sphere.obj")) {
        std::cerr << "Failed to load sun" << std::endl;
    }

    if (!sun.loadTexture("Textures/2k_sun.jpg")) {
        std::cerr << "Failed to load sun texture\n";
    }
    sun.setShininess(8.0f);

    if (!ground.init("blinn_phong.vert", "blinn_phong.frag", "Objects/flat.obj")) {
        std::cerr << "Failed to load ground" << std::endl;
    }

    if (!ground.loadTexture("Textures/grass.jpg")) {
        std::cerr << "Failed to load ground texture\n";
    }
    ground.setShininess(0.1f);

    if (!board.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Board.obj")) {
        std::cerr << "Failed to load board" << std::endl;
    }
    if (!board.loadTexture("Textures/Wood051_1K-JPG_Color_21.jpeg")) {
        std::cerr << "Failed to load board texture\n";
    }
    board.setShininess(2.0f);

    if (!king.init("blinn_phong.vert", "blinn_phong.frag", "Objects/King.obj")) {
        std::cerr << "Failed to load king" << std::endl;
    }
    if (!king.loadTexture("Textures/King_BLACK_albedo_EDITED_30.jpeg")) {
        std::cerr << "Failed to load king texture\n";
    }
    king.setShininess(10.0f);

    if (!queen.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Queen.obj")) {
        std::cerr << "Failed to load queen" << std::endl;
    }
    if (!queen.loadTexture("Textures/Queen_BLACK_albedo_EDITED_39.jpeg")) {
        std::cerr << "Failed to load queen texture\n";
    }
    queen.setShininess(10.0f);

    if (!bishop.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Bishop.obj")) {
        std::cerr << "Failed to load bishop" << std::endl;
    }
    if (!bishop.loadTexture("Textures/Bishop_BLACK_albedo_EDITED_24.jpeg")) {
        std::cerr << "Failed to load bishop texture\n";
    }
    bishop.setShininess(10.0f);

    if (!knight.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Knight.obj")) {
        std::cerr << "Failed to load knight" << std::endl;
    }
    if (!knight.loadTexture("Textures/Knight_BLACK_albedo_EDITED_33.jpeg")) {
        std::cerr << "Failed to load knight texture\n";
    }
    knight.setShininess(10.0f);

    if (!pawn.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Pawn.obj")) {
        std::cerr << "Failed to load pawn" << std::endl;
    }
    if (!pawn.loadTexture("Textures/Pawn_BLACK_albedo_EDITED_36.jpeg")) {
        std::cerr << "Failed to load pawn texture\n";
    }
    pawn.setShininess(10.0f);

    if (!castle.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Castle.obj")) {
        std::cerr << "Failed to load castle" << std::endl;
    }
    if (!castle.loadTexture("Textures/Castle_BLACK_albedo_EDITED_27.jpeg")) {
        std::cerr << "Failed to load castle texture\n";
    }
    castle.setShininess(10.0f);

    if (!bishop2.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Bishop.obj")) {
        std::cerr << "Failed to load bishop" << std::endl;
    }
    if (!bishop2.loadTexture("Textures/Bishop_BLACK_albedo_EDITED_24.jpeg")) {
        std::cerr << "Failed to load bishop texture\n";
    }
    bishop2.setShininess(10.0f);

    if (!knight2.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Knight.obj")) {
        std::cerr << "Failed to load knight" << std::endl;
    }
    if (!knight2.loadTexture("Textures/Knight_BLACK_albedo_EDITED_33.jpeg")) {
        std::cerr << "Failed to load knight texture\n";
    }
    knight2.setShininess(10.0f);

    if (!pawn2.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Pawn.obj")) {
        std::cerr << "Failed to load pawn" << std::endl;
    }
    if (!pawn2.loadTexture("Textures/Pawn_BLACK_albedo_EDITED_36.jpeg")) {
        std::cerr << "Failed to load pawn texture\n";
    }
    pawn2.setShininess(10.0f);

    if (!castle2.init("blinn_phong.vert", "blinn_phong.frag", "Objects/Castle.obj")) {
        std::cerr << "Failed to load castle" << std::endl;
    }
    if (!castle2.loadTexture("Textures/Castle_BLACK_albedo_EDITED_27.jpeg")) {
        std::cerr << "Failed to load castle texture\n";
    }
    castle2.setShininess(10.0f);

    glClearColor(0.2745f, 0.5098f, 0.7059f, 1.0f); // Light blue sky

    proj = glm::perspective(
        glm::radians(45.0f),              // FOV
        aspect,                  // aspect ratio (hard-coded for now)
        0.1f,                             // near plane
        500.0f                            // far plane
    );
	glEnable(GL_DEPTH_TEST);

}

void display(GLFWwindow* window, double currentTime)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    float time = static_cast<float>(currentTime);

    glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraDirection, cameraUp);

    // Animation Setup
    float kingHover = 0.025f * sin(animationPhase * 2.0f);
    float queenHover = 0.025f * sin(animationPhase * 2.0f + glm::pi<float>());

    float knightMotion = 0.1f * sin(animationPhase * 3.0f);
    float knight2Motion = 0.1f * sin(animationPhase * 3.0f + glm::pi<float>());

    float bishopMotion = 0.1f * sin(animationPhase * 3.0f);
    float bishop2Motion = 0.1f * sin(animationPhase * 3.0f + glm::pi<float>());

    float pawnOrbit = animationPhase * 270.0f;
    float pawn2Orbit = animationPhase * -270.0f;

    float castleOrbit = animationPhase * 270.0f;
    float castle2Orbit = animationPhase * -270.0f;

    // Moving Sun / Light Source
    float sunOrbitRadius = 50.0f;
    float sunX = sin(animationPhase * 0.15f) * sunOrbitRadius;
    float sunZ = cos(animationPhase * 0.15f) * sunOrbitRadius;

    glm::vec3 sunPosition = glm::vec3(sunX, 25.0f, sunZ);

    Light myLight;
    myLight.position = sunPosition;
    myLight.ambient = glm::vec3(0.08f);
    myLight.diffuse = glm::vec3(0.9f);
    myLight.specular = glm::vec3(0.8f);
    myLight.attenuation = glm::vec3(1.0f, 0.0005f, 0.000005f);

    updateCameraUBO(cameraUBO, view, proj);
    updateLightUBO(lightUBO, myLight, view);

    // Sun

    float sunSpin = currentTime * 10.0f;

    sun.resetTransform();
    sun.translate(sunPosition);
    sun.scale(glm::vec3(3.0f));
    sun.rotate(sunSpin, glm::vec3(0.0f, 1.0f, 0.0f));
    sun.draw(time);

    // Ground

    glm::mat4 groundModel = glm::mat4(1.0f);
    groundModel = glm::translate(groundModel, glm::vec3(0.0f, -3.0f, 0.0f));
    groundModel = glm::scale(groundModel, glm::vec3(1000.0f, 1.0f, 1000.0f));

    ground.resetTransform();
    ground.draw(groundModel, time);

    // Matrix Stack

    std::stack<glm::mat4> modelStack;
    modelStack.push(glm::mat4(1.0f));

    modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.0f, 0.0f, -5.0f));

    // Level 1 - Board

    modelStack.push(modelStack.top());
    {
        modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.0f, -2.7f, 0.0f));
        modelStack.top() = glm::scale(modelStack.top(), glm::vec3(10.0f));

        board.resetTransform();
        board.translate(glm::vec3(0.0f, -0.02f, 0.0f));
        board.scale(glm::vec3(2.0f, 1.0f, 2.0f));
        board.draw(modelStack.top(), time);

        // Level 2A - King

        modelStack.push(modelStack.top());
        {
            modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.3f, 0.05f + kingHover, 0.0f));
            modelStack.top() = glm::rotate(modelStack.top(), glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));

            king.resetTransform();
            king.draw(modelStack.top(), time);

            // Level 3A - Knight

            modelStack.push(modelStack.top());
            {
                modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.1f, 0.0f, 0.2f + knightMotion));

                knight.resetTransform();
                knight.draw(modelStack.top(), time);

                // Level 4A - Pawn

                modelStack.push(modelStack.top());
                {
                    modelStack.top() = glm::rotate(modelStack.top(), glm::radians(pawnOrbit), glm::vec3(0.0f, 1.0f, 0.0f));
                    modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.0f, -0.025f, 0.05f));

                    pawn.resetTransform();
                    pawn.draw(modelStack.top(), time);
                }
                modelStack.pop();
            }
            modelStack.pop();

            // Level 3A2 - Knight2

            modelStack.push(modelStack.top());
            {
                modelStack.top() = glm::translate(modelStack.top(), glm::vec3(-0.1f, 0.0f, 0.2f + knight2Motion));

                knight2.resetTransform();
                knight2.draw(modelStack.top(), time);

                modelStack.push(modelStack.top());
                {
                    modelStack.top() = glm::rotate(modelStack.top(), glm::radians(pawn2Orbit), glm::vec3(0.0f, 1.0f, 0.0f));
                    modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.0f, -0.025f, 0.05f));

                    pawn2.resetTransform();
                    pawn2.draw(modelStack.top(), time);
                }
                modelStack.pop();
            }
            modelStack.pop();
        }
        modelStack.pop();

        // Level 2B - Queen

        modelStack.push(modelStack.top());
        {
            modelStack.top() = glm::translate(modelStack.top(), glm::vec3(-0.3f, 0.05f + queenHover, 0.0f));
            modelStack.top() = glm::rotate(modelStack.top(), glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));

            queen.resetTransform();
            queen.draw(modelStack.top(), time);

            // Level 3B - Bishop

            modelStack.push(modelStack.top());
            {
                modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.1f, 0.0f, 0.2f + bishopMotion));

                bishop.resetTransform();
                bishop.draw(modelStack.top(), time);

                modelStack.push(modelStack.top());
                {
                    modelStack.top() = glm::rotate(modelStack.top(), glm::radians(castleOrbit), glm::vec3(0.0f, 1.0f, 0.0f));
                    modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.0f, 0.0f, 0.05f));

                    castle.resetTransform();
                    castle.draw(modelStack.top(), time);
                }
                modelStack.pop();
            }
            modelStack.pop();

            // Level 3B2 - Bishop2

            modelStack.push(modelStack.top());
            {
                modelStack.top() = glm::translate(modelStack.top(), glm::vec3(-0.1f, 0.0f, 0.2f + bishop2Motion));

                bishop2.resetTransform();
                bishop2.draw(modelStack.top(), time);

                modelStack.push(modelStack.top());
                {
                    modelStack.top() = glm::rotate(modelStack.top(), glm::radians(castle2Orbit), glm::vec3(0.0f, 1.0f, 0.0f));
                    modelStack.top() = glm::translate(modelStack.top(), glm::vec3(0.0f, 0.0f, 0.05f));

                    castle2.resetTransform();
                    castle2.draw(modelStack.top(), time);
                }
                modelStack.pop();
            }
            modelStack.pop();
        }
        modelStack.pop();
    }
    modelStack.pop();
}

void createUBOs()
{
    // Camera UBO
    glGenBuffers(1, &cameraUBO);
    glBindBuffer(GL_UNIFORM_BUFFER, cameraUBO);
    glBufferData(GL_UNIFORM_BUFFER,
        2 * sizeof(glm::mat4),
        nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER,
        CAMERA_BINDING_POINT,
        cameraUBO);

    // Light UBO
    glGenBuffers(1, &lightUBO);
    glBindBuffer(GL_UNIFORM_BUFFER, lightUBO);
    glBufferData(GL_UNIFORM_BUFFER,
        sizeof(LightUBO),
        nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER,
        LIGHT_BINDING_POINT,
        lightUBO);

    glBindBuffer(GL_UNIFORM_BUFFER, 0);  // Unbind buffers
}

void updateCameraUBO(GLuint cameraUBO, const glm::mat4& view, const glm::mat4& projection)
{
    glBindBuffer(GL_UNIFORM_BUFFER, cameraUBO);
    glBufferSubData(GL_UNIFORM_BUFFER,
        0,
        sizeof(glm::mat4),
        glm::value_ptr(view));
    glBufferSubData(GL_UNIFORM_BUFFER,
        sizeof(glm::mat4),
        sizeof(glm::mat4),
        glm::value_ptr(projection));
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void updateLightUBO(GLuint lightUBO, const Light& light, const glm::mat4& view)
{
    LightUBO data;
    data.lightPosition = glm::vec3(view * glm::vec4(light.position, 1.0f));
    data.lightAmbient = light.ambient;
    data.lightDiffuse = light.diffuse;
    data.lightSpecular = light.specular;
    data.lightAttenuation = light.attenuation;

    glBindBuffer(GL_UNIFORM_BUFFER, lightUBO);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(LightUBO), &data);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

int main() {
    ShowWindow(GetConsoleWindow(), SW_MINIMIZE);

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); //Needed for MacOS
    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Matrix Stacking", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        return -1;
    }

    glfwFocusWindow(window);
    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, mouse_callback);

    glewExperimental = GL_TRUE;  // Ensures all extensions are loaded including Core Profiles
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    glfwSwapInterval(1);  // enables Vsync3

    init(window);
    createUBOs();

    double animationTime = 0.0f;
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (!paused) {
            animationTime = glfwGetTime() - totalPausedTime;
            animationPhase += animationSpeedScaler * deltaTime;
        }

        processInput(window);
        display(window, animationTime);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    sun.cleanup();
    ground.cleanup();
    board.cleanup();
    king.cleanup();
    queen.cleanup();
    bishop.cleanup();
    knight.cleanup();
    pawn.cleanup();
    castle.cleanup();
    bishop2.cleanup();
    knight2.cleanup();
    pawn2.cleanup();
    castle2.cleanup();

    destroyWindow(window);
    return 0;
}
