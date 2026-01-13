#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec2 fragTexCoord;
layout(location = 2) in vec3 fragNormal;
layout(location = 3) in vec3 fragPos;

layout(binding = 1) uniform sampler2D texSampler;

layout(push_constant) uniform PushConstants {
    layout(offset = 64) vec3 lightPos; // after mat4 model (64 bytes)
    layout(offset = 80) vec3 viewPos;  // vecs are 16-byte aligned in std140 technically? Push constant layout is std430-ish.
                // explicitly using offset to be safe.
                // 64 (mat4) -> 16 bytes (vec3) -> 80.
    layout(offset = 96) vec3 lightColor;
} push;

layout(location = 0) out vec4 outColor;

void main() {
    vec3 color = texture(texSampler, fragTexCoord).rgb;
    
    // Ambient
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * push.lightColor;
  
    // Diffuse 
    vec3 norm = normalize(fragNormal);
    vec3 lightDir = normalize(push.lightPos - fragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * push.lightColor;
    
    // Specular
    float specularStrength = 0.5;
    vec3 viewDir = normalize(push.viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, norm);  
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * push.lightColor;  
    
    vec3 result = (ambient + diffuse + specular) * color;
    outColor = vec4(result, 1.0);
}
