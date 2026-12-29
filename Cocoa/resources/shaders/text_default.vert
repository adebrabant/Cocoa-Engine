#version 330 core

layout(location = 0) in vec3 a_WorldPosition;
layout(location = 1) in vec4 a_Color;
layout(location = 2) in vec2 a_TexCoord;
layout(location = 3) in flat uint a_TexIndex;

uniform mat4 u_ViewProjectionMatrix;

out vec4 v_Color;
out vec2 v_TexCoord;
out flat uint v_TexIndex;

void main() {
    gl_Position = u_ViewProjectionMatrix * vec4(a_WorldPosition, 1.0);
    v_Color = a_Color;
    v_TexCoord = a_TexCoord;
    v_TexIndex = a_TexIndex;
}
