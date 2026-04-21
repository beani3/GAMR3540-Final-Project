#version 460 core 

#extension GL_ARB_bindless_texture : require

layout (location = 0) out vec4 fragColor;

in vec2 aUV;
in sampler2D aTexHandle;

void main() {
	fragColor = texture(aTexHandle, aUV);
}