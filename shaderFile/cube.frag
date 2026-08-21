#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

uniform float ambientStrength;
uniform vec3 lightColor;
uniform vec3 objectColor;
uniform vec3 lightPos;

void main(){
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 ambient = ambientStrength * lightColor;
    vec3 norm = normalize(Normal);
    float diff = max(dot(lightDir, norm), 0.0);
    vec3 diffuse = diff * lightColor;
    vec3 result = (diffuse + ambient) * objectColor;
    FragColor = vec4(result, 1.f);
}