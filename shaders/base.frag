#version 330 core
out vec4 color;

in vec2 UV;
in vec3 NORMAL;

uniform sampler2D albedo;

void main() {
    color = texture(albedo, UV);
    if(color.a == 0) discard;
}
