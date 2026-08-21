#version 330 core
layout(location = 0) in vec3 aPos;
layout(locatiob = 1) in vec3 aNormal;

out vec3 Normal;
out vec3 FragColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main(){
    gl_Position = projection * view * model * vec4(aPos, 1.f);
    FragColor = vec3(model * vec4(aPos, 1.f));
    Normal = aNormal;
}