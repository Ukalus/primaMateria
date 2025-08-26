#version 330 core
in vec3 FragPos;  // interpolated from vertex shader
in vec3 Normal;   // interpolated normal

uniform vec3 lightPos;

out vec4 FragColor;

void main()
{
    vec3 objectColor = vec3(1.0, 0.5, 0.0);

    // normalize the interpolated normal
    vec3 norm = normalize(Normal);

    // direction from fragment to light
    vec3 lightDir = normalize(lightPos - FragPos);

    // diffuse component
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * objectColor;

    // ambient component
    vec3 ambient = 0.9 * objectColor;

    // simple Phong-like lighting
    FragColor = vec4(ambient + diffuse, 1.0);
}
