#version 330 core
layout(location = 0) in vec3 vert_pos;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec3 normal;

uniform mat4 model, projection;

out vec2 UV;
out vec3 NORMAL;

void main() {
    UV = uv;

    gl_Position = projection * model * vec4(vert_pos, 1.0);
}
