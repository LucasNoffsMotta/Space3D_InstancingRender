#pragma once
#include <cstdint>


enum eTextureType : uint8_t {
	Diffuse,
	Specular,
	Diffuse_CubeMap,
	ReflectionMap,
	DirLight_ShadowMap,
	SpotLight_ShadowMap
};
