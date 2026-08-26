#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <string>
#include <shader.h>
#include <camera.h>
#define WIDTH 800
#define HEIGHT 670
using namespace std;
using namespace glm;
const static std::string BasicPath = "/home/l/CLionProjects/GL_ray/shaderFile/";
const static std::string vertName1 = "cube.vert";
const static std::string fragName1 = "cube.frag";
const static std::string vertName2 = "light.vert";
const static std::string fragName2 = "light.frag";
const static float vertices[] = {
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,

    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,

    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f,

    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,

    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,

    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f
};
static float ambientStrength = .5f;
static float cmaYaw;
static vec3 lightPos(1.2f, 1.0f, 2.0f);

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow *window = glfwCreateWindow(WIDTH,HEIGHT, "Ray", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc) glfwGetProcAddress);

    Shader lightShader, cubeShader;
    lightShader.BuildShader(BasicPath + vertName2, BasicPath + fragName2);
    cubeShader.BuildShader(BasicPath + vertName1, BasicPath + fragName1);
    GLuint lightVAO, cubeVAO, VBO;
    glGenVertexArrays(1, &lightVAO);
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices,GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3,GL_FLOAT,GL_FALSE, 6 * sizeof(float), (void *) 0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3,GL_FLOAT,GL_FALSE, 6 * sizeof(float), (void *) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3,GL_FLOAT,GL_FALSE, 6 * sizeof(float), (void *) 0);
    glEnableVertexAttribArray(0);
    glEnable(GL_DEPTH_TEST);
    cubeShader.Use();
    Camera cma(WIDTH,HEIGHT);
    cma.Register(window);
    mat4 model;
    mat4 view;
    mat4 projection;
    vec3 cameraPos;
    cubeShader.SetFloat("ambientStrength", .5f);
    ImGuiIO &io = cma.RegisterImgui(window);
    cmaYaw = cma.GetYaw();
    cameraPos = cma.GetCameraPosition();
    cubeShader.SetVec3("viewPos", cameraPos);
    while (!glfwWindowShouldClose(window)) {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::Begin("Control Face");
        ImGui::SliderFloat("Ambient Strength", &ambientStrength, 0.f, 1.f);
        ImGui::Text("Camera Pos %.1f,%.1f,%.1f", cameraPos.x, cameraPos.y, cameraPos.z);
        ImGui::End();
        glClearColor(0.1f, 0.2f, 0.35f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        cubeShader.Use();
        model = mat4(1.f);
        view = cma.GetView();
        projection = cma.GetProjection();
        cma.Run(window);
        cmaYaw = cma.GetYaw();
        cameraPos = cma.GetCameraPosition();
        cubeShader.SetVec3("viewPos", cameraPos);
        cubeShader.SetFloat("ambientStrength", ambientStrength);
        cubeShader.SetMat4("model", model);
        cubeShader.SetMat4("view", view);
        cubeShader.SetMat4("projection", projection);
        cubeShader.SetVec3("lightColor", vec3(1.f, 1.f, 1.f));
        cubeShader.SetVec3("objectColor", vec3(1.0f, 0.5f, 0.31f));
        cubeShader.SetVec3("lightPos", lightPos);
        glBindVertexArray(cubeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        lightShader.Use();
        model = mat4(1.f);
        model = translate(model, lightPos);
        model = scale(model, vec3(.2f));
        model = rotate(model, radians(30.f), vec3(0, 1, 0));
        lightShader.SetMat4("model", model);
        lightShader.SetMat4("view", view);
        lightShader.SetMat4("projection", projection);
        glBindVertexArray(lightVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwPollEvents();
        glfwSwapBuffers(window);
    }
    cubeShader.ClearSource();
    lightShader.ClearSource();
    return 0;
}
