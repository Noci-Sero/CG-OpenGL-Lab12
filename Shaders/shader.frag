#version 330 core

out vec4 colour;
in vec4 vCol;
in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D texture1;
uniform sampler2D texture2;

uniform vec3 lightColour;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform float ambientStrength;
uniform float diffuseStrength;
uniform float specularStrength;
uniform float shininess;

vec3 ambientLight() {
    vec3 ambient = ambientStrength * lightColour;
    return ambient;
}

vec3 diffuseLight() {
    // diffuse light = normal dot light direction
    vec3 norm = normalize(Normal);
    // light direction = light position - fragment position
    // fragment position = position of vertex in world space
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0) * diffuseStrength;
    vec3 diffuse = diffuseStrength * diff * lightColour;
    return diffuse;
}

vec3 specularLight() {

    // specular light = view direction dot reflect direction
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);

    vec3 reflectDir = reflect(-lightDir, norm);
    vec3 viewDir = normalize(viewPos - FragPos);

    // Phong specular
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);

    // Blinn-Phong specular
    vec3 halfDir = normalize((lightDir + viewDir) / 2);
    float spec = pow(max(dot(norm, halfDir), 0.0), shininess);

    vec3 specular = specularStrength * spec * lightColour;
    return specular;
}

void main() {
    vec4 tex1 = texture(texture1, TexCoord);
    // vec4 tex2 = texture(texture2, TexCoord);

    // colour = mix(tex1, tex2, tex2.a);
    colour = texture(texture1, TexCoord) * vec4(ambientLight() + diffuseLight() + specularLight(), 1.0);
}
