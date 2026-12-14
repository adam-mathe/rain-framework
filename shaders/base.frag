#version 330 core
out vec4 color;

in vec2 UV;

uniform sampler2D albedo;

void main() {
    color = texture(abledo, UV);
    if(color.a == 0) discard;
}
