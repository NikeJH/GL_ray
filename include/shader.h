#ifndef _SHADER_
#define _SHADER_
#endif // _SHADER_
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include<string>
#include<fstream>
#include<iostream>

class Shader {
private:
    GLuint _VAO, _VBO, _EBO, _PROGRAM;

public:
    Shader() : _VAO(0), _VBO(0), _EBO(0), _PROGRAM(0) {
    }
    void ClearSource() {
        glDeleteVertexArrays(1, &_VAO);
        glDeleteBuffers(1, &_VBO);
        glDeleteBuffers(1, &_EBO);
        glDeleteProgram(_PROGRAM);
    }

    bool BuildShader(GLuint &program, const char *vertPath, const char *fragPath) {
        int success;
        char info[512];
        GLuint vert, frag;
        std::ifstream shaderFile;
        std::string fileLine;
        std::string vertContent;
        std::string fragContent;
        shaderFile.open(vertPath, std::ios::in);
        if (!shaderFile.is_open()) {
            std::cout << "VERT_OPEN_FAIL" << std::endl;
            return false;
        }
        while (std::getline(shaderFile, fileLine)) {
            vertContent += fileLine;
            vertContent += "\n";
        }
        std::cout << "#########################\n" << vertPath << " BEGIN \n" << vertContent << std::endl;
        std::cout << vertPath << " END \n";
        shaderFile.close();
        fileLine = "";
        shaderFile.open(fragPath, std::ios::in);
        while (std::getline(shaderFile, fileLine)) {
            fragContent += fileLine;
            fragContent += "\n";
        }
        std::cout << fragPath << "\n" << fragContent << std::endl;
        std::cout << fragPath << " END \n#########################\n";
        if (vertContent.empty() || fragContent.empty()) {
            std::cout << "EMPTY_FILE" << std::endl;
            return false;
        } else {
            const char *vertMess = vertContent.c_str();
            const char *fragMess = fragContent.c_str();
            vert = glCreateShader(GL_VERTEX_SHADER);
            frag = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(vert, 1, &vertMess, NULL);
            glShaderSource(frag, 1, &fragMess, NULL);
            glCompileShader(vert);
            glCompileShader(frag);
            glGetShaderiv(vert, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(vert, 512, NULL, info);
                std::cout << "VERTSHADER_FAIL: \n" << info << std::endl;
                return false;
            }

            glGetShaderiv(frag, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(frag, 512, NULL, info);
                std::cout << "FRAGSHADER_FAIL: \n" << info << std::endl;
                return false;
            }
            program = glCreateProgram();
            glAttachShader(program, vert);
            glAttachShader(program, frag);
            glLinkProgram(program);
            glDeleteShader(vert);
            glDeleteShader(frag);
            glGetProgramiv(program, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(program, 512, NULL, info);
                std::cout << "PROGRAMLINK_FAIL: \n" << info << std::endl;
                return false;
            }
            glUseProgram(program);
            _PROGRAM = program;
            return true;
        }
    }

    bool BuildShader(const std::string vertPath, const std::string fragPath) {
        int success;
        char info[512];
        GLuint vert, frag;
        std::ifstream shaderFile;
        std::string fileLine;
        std::string vertContent;
        std::string fragContent;
        shaderFile.open(vertPath.c_str(), std::ios::in);
        if (!shaderFile.is_open()) {
            std::cout << "VERT_OPEN_FAIL" << std::endl;
            return false;
        }
        while (std::getline(shaderFile, fileLine)) {
            vertContent += fileLine;
            vertContent += "\n";
        }
        std::cout << "#########################\n" << vertPath << " BEGIN \n" << vertContent << std::endl;
        std::cout << vertPath << " END \n";
        shaderFile.close();
        fileLine = "";
        shaderFile.open(fragPath.c_str(), std::ios::in);
        while (std::getline(shaderFile, fileLine)) {
            fragContent += fileLine;
            fragContent += "\n";
        }
        std::cout << fragPath << "\n" << fragContent << std::endl;
        std::cout << fragPath << " END \n#########################\n";
        if (vertContent.empty() || fragContent.empty()) {
            std::cout << "EMPTY_FILE" << std::endl;
            return false;
        } else {
            const char *vertMess = vertContent.c_str();
            const char *fragMess = fragContent.c_str();
            vert = glCreateShader(GL_VERTEX_SHADER);
            frag = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(vert, 1, &vertMess, NULL);
            glShaderSource(frag, 1, &fragMess, NULL);
            glCompileShader(vert);
            glCompileShader(frag);
            glGetShaderiv(vert, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(vert, 512, NULL, info);
                std::cout << "VERTSHADER_FAIL: \n" << info << std::endl;
                return false;
            }

            glGetShaderiv(frag, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(frag, 512, NULL, info);
                std::cout << "FRAGSHADER_FAIL: \n" << info << std::endl;
                return false;
            }
            GLuint program;
            program = glCreateProgram();
            glAttachShader(program, vert);
            glAttachShader(program, frag);
            glLinkProgram(program);
            glDeleteShader(vert);
            glDeleteShader(frag);
            glGetProgramiv(program, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(program, 512, NULL, info);
                std::cout << "PROGRAMLINK_FAIL: \n" << info << std::endl;
                return false;
            }
            glUseProgram(program);
            _PROGRAM = program;
            return true;
        }
    }

    bool BuildShader(const char *vertPath, const char *fragPath) {
        int success;
        char info[512];
        GLuint vert, frag;
        std::ifstream shaderFile;
        std::string fileLine;
        std::string vertContent;
        std::string fragContent;
        shaderFile.open(vertPath, std::ios::in);
        if (!shaderFile.is_open()) {
            std::cout << "VERT_OPEN_FAIL" << std::endl;
            return false;
        }
        while (std::getline(shaderFile, fileLine)) {
            vertContent += fileLine;
            vertContent += "\n";
        }
        std::cout << "#########################\n" << vertPath << " BEGIN \n" << vertContent << std::endl;
        std::cout << vertPath << " END \n";
        shaderFile.close();
        fileLine = "";
        shaderFile.open(fragPath, std::ios::in);
        while (std::getline(shaderFile, fileLine)) {
            fragContent += fileLine;
            fragContent += "\n";
        }
        std::cout << fragPath << "\n" << fragContent << std::endl;
        std::cout << fragPath << " END \n#########################\n";
        if (vertContent.empty() || fragContent.empty()) {
            std::cout << "EMPTY_FILE" << std::endl;
            return false;
        } else {
            const char *vertMess = vertContent.c_str();
            const char *fragMess = fragContent.c_str();
            vert = glCreateShader(GL_VERTEX_SHADER);
            frag = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(vert, 1, &vertMess, NULL);
            glShaderSource(frag, 1, &fragMess, NULL);
            glCompileShader(vert);
            glCompileShader(frag);
            glGetShaderiv(vert, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(vert, 512, NULL, info);
                std::cout << "VERTSHADER_FAIL: \n" << info << std::endl;
                return false;
            }

            glGetShaderiv(frag, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(frag, 512, NULL, info);
                std::cout << "FRAGSHADER_FAIL: \n" << info << std::endl;
                return false;
            }
            GLuint program;
            program = glCreateProgram();
            glAttachShader(program, vert);
            glAttachShader(program, frag);
            glLinkProgram(program);
            glDeleteShader(vert);
            glDeleteShader(frag);
            glGetProgramiv(program, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(program, 512, NULL, info);
                std::cout << "PROGRAMLINK_FAIL: \n" << info << std::endl;
                return false;
            }
            glUseProgram(program);
            _PROGRAM = program;
            return true;
        }
    }

    void Use() {
        glUseProgram(_PROGRAM);
    }

    void SetInt(GLuint program, const char *name, int value) {
        glUseProgram(program);
        glUniform1i(glGetUniformLocation(program, name), value);
    }

    void SetInt(const char *name, int value) {
        glUseProgram(_PROGRAM);
        glUniform1i(glGetUniformLocation(_PROGRAM, name), value);
    }

    void SetVec3(const char *name, const glm::vec3 &value) {
        glUseProgram(_PROGRAM);
        glUniform3fv(glGetUniformLocation(_PROGRAM, name), 1, &value[0]);
    }

    void SetMat4(const char *name, const glm::mat4 &value) {
        glUseProgram(_PROGRAM);
        glUniformMatrix4fv(glGetUniformLocation(_PROGRAM, name), 1,GL_FALSE, value_ptr(value));
    }

    void SetFloat(GLuint program, const char *name, float value) {
        glUseProgram(program);
        glUniform1f(glGetUniformLocation(program, name), value);
    }

    void SetFloat(const char *name, float value) {
        glUseProgram(_PROGRAM);
        glUniform1f(glGetUniformLocation(_PROGRAM, name), value);
    }
};
