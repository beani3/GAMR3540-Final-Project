#version 460 core 

#extension GL_ARB_bindless_texture : require

layout (location = 0) out vec4 fragColor;

in vec2 aUV;
flat in uint64_t aTexHandle;

void main() {
	sampler2D tex = sampler2D(aTexHandle);
	fragColor = texture(tex, aUV);
}