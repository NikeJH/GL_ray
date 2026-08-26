#ifndef CAMERA_H
#define CAMERA_H

#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<iomanip>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>

using namespace std;
using namespace glm;

class Camera {
private:
    mat4 view;
    mat4 project;
    vec3 cameraPos;
    vec3 front;
    vec3 up;
    float yaw, pitch;
    float lastX;
    float lastY;
    float fov, senti;
    float deltaTime, lastTime, aspect;
    bool firstMouse;
    bool isDown;
    ImGuiIO io;
    inline static bool isDisable = false;

    void Scroll_Callback(GLFWwindow *window, double xoffset, double yoffset) {
        fov -= (float) yoffset;
        if (fov < 1.f) fov = 1.f;
        if (fov > 45.f)fov = 45.f;
    }

    void UpdateView() {
        project = perspective(radians(fov), aspect, 0.1f, 100.f);
        view = lookAt(cameraPos, cameraPos + front, up);
    }

    static void StaticMouseCallback(GLFWwindow *window, double xpos, double ypos) {
        Camera *cma = static_cast<Camera *>(glfwGetWindowUserPointer(window));
        if (cma && !isDisable) {
            cma->Mouse_Callback(window, xpos, ypos);
        } else {
        }
    }

    static void StaticScrollCallback(GLFWwindow *window, double xoffset, double yoffset) {
        Camera *cma = static_cast<Camera *>(glfwGetWindowUserPointer(window));
        if (cma) {
            cma->Scroll_Callback(window, xoffset, yoffset);
        } else {
        }
    }

    void Mouse_Callback(GLFWwindow *window, double xposIn, double yposIn) {
        float xpos = static_cast<float>(xposIn);
        float ypos = static_cast<float>(yposIn);
        if (firstMouse) {
            lastX = xpos;
            lastY = ypos;
            firstMouse = false;
        }
        float offsetX = (xpos - lastX);
        float offsetY = (ypos - lastY);
        offsetX *= senti;
        offsetY *= senti;
        lastX = xpos;
        lastY = ypos;
        yaw += offsetX;
        pitch += offsetY;
        // cout << "YAW " << yaw << " PITCH " << pitch << endl;
        if (pitch > 179.f)pitch = 179.f;
        if (pitch < 0.f)pitch = 0.f;
        front.x = sin(radians(pitch)) * cos(radians(yaw));
        front.z = sin(radians(pitch)) * sin((radians(yaw)));
        front.y = cos(radians(pitch));
        front = normalize(front);
    }

    void MoveView(GLFWwindow *window) {
        float cameraSpeed = static_cast<float>(6 * deltaTime);
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }
        if (glfwGetKey(window,GLFW_KEY_SPACE) == GLFW_PRESS) {
            isDown = true;
        }
        if (glfwGetKey(window,GLFW_KEY_SPACE) == GLFW_RELEASE) {
            if (isDown) {
                isDown = false;
                firstMouse = true;
                if (glfwGetInputMode(window,GLFW_CURSOR) == GLFW_CURSOR_NORMAL) {
                    glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_DISABLED);
                    isDisable = false;
                } else if (glfwGetInputMode(window,GLFW_CURSOR) == GLFW_CURSOR_DISABLED) {
                    glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_NORMAL);
                    isDisable = true;
                }
            }
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS || glfwGetKey(window,GLFW_KEY_W) == GLFW_PRESS) {
            cameraPos += cameraSpeed * front;
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS || glfwGetKey(window,GLFW_KEY_S) == GLFW_PRESS) {
            cameraPos -= cameraSpeed * front;
        }
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS || glfwGetKey(window,GLFW_KEY_A) == GLFW_PRESS) {
            cameraPos -= normalize(cross(front, up)) * cameraSpeed;
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS || glfwGetKey(window,GLFW_KEY_D) == GLFW_PRESS) {
            cameraPos += normalize(cross(front, up)) * cameraSpeed;
        }
    }

    void GetDeltaTime() {
        float currentTime = static_cast<float>(glfwGetTime());
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;
    }

public:
    // yaw初始与x的夹角对应angle.x，pitch是和y的夹角对应angle.y
    Camera(float WIDTH, float HEIGHT
           , const char *viewName = "View",
           const char *projectName = "Project"
           , vec3 _pos = vec3(0.f, 0.f, -4.f)
           , vec2 angle = vec2(90.f, 90.f)
           , vec3 _up = vec3(0.f, 1.f, 0.f)
    ) : cameraPos(_pos), yaw(angle.x), pitch(angle.y), io{}
        , up(_up), fov(45.f), senti(0.06f), aspect(WIDTH / HEIGHT), isDown(false)
        , firstMouse(true), deltaTime(0), lastTime(0), lastX(WIDTH / 2.f), lastY(HEIGHT / 2.f) {
        front = vec3(sin(radians(pitch)) * cos(radians(yaw))
                     , cos(radians(pitch))
                     , sin(radians(pitch)) * sin((radians(yaw))));
        view = lookAt(cameraPos, cameraPos + front, up);
        project = perspective(radians(fov), aspect, 0.1f, 100.f);
    }

    // 在 Camera 类 public 下添加：
    [[nodiscard]] vec3 GetFront() const { return front; }
    [[nodiscard]] mat4 GetView() const { return view; }
    [[nodiscard]] mat4 GetProjection() const { return project; }
    [[nodiscard]] float GetYaw() const { return yaw; };
    [[nodiscard]] vec3 GetCameraPosition() const { return cameraPos; }
    void SetYaw(float _yaw) { yaw = _yaw; };
    [[nodiscard]] float GetPitch() { return pitch; };
    void SetPitch(float _pitch) { pitch = _pitch; };

    void Register(GLFWwindow *window) {
        glfwSetWindowUserPointer(window, this);
        glfwSetCursorPosCallback(window, StaticMouseCallback);
        glfwSetScrollCallback(window, StaticScrollCallback);
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }

    [[nodiscard]] ImGuiIO &RegisterImgui(GLFWwindow *window) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO &io = ImGui::GetIO();
        ImGui::StyleColorsDark();
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 330 core");
        return io;
    }

    void Run(GLFWwindow *window) {
        GetDeltaTime();
        MoveView(window);
        UpdateView();
    }
};

#endif // !CMERA_H
