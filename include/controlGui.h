//
// Created by l on 2026/8/21.
//

#ifndef GL_RAY_CONTROLGUI_H
#define GL_RAY_CONTROLGUI_H
#include <imgui.h>
#include <GLFW/glfw3.h>


class controlGui {
private:
    ImGuiIO io;
public:
    controlGui(GLFWwindow* window):io{} {

    }
};


#endif //GL_RAY_CONTROLGUI_H
