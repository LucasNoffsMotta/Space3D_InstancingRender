#pragma once
#include <string>

namespace VoidEngine::Helper::UniformConstants
{
	inline constexpr const  char* MODEL = "model";
	inline constexpr const  char* VIEW_POS = "viewPos";
	inline constexpr const  char* LIGHT_SPACE_MATRIX = "lightSpaceMatrix";
	inline constexpr const  char* DIR_LIGHT_SPACE_MATRIX = "dirLightSpaceMatrix";
	inline constexpr const  char* SPOT_LIGHT_SPACE_MATRIX = "spotLightSpaceMatrix";
	inline constexpr const  char* SHADOWMAP_USE_INSTANCED = "useInstanced";

	inline constexpr const  char* RENDER_MODE_FULL_LIGHTS_REFLECTION = "rm.Full_LightsAndReflection";
	inline constexpr const  char* RENDER_MODE_DEBUG = "rm.DebugMode";
	inline constexpr const  char* RENDER_MODE_DEPTH_TEST = "rm.DepthTestMode";
	inline constexpr const  char* RENDER_MODE_LIGHTS_OFF  = "rm.LightsOff";


	//Mesh / Material uniforms
	inline constexpr const char* HAS_TEXTURE = "hasTexture";
	inline constexpr const char* MATERIAL_USE_COLOR = "material.useColor";
	inline constexpr const char* HAS_REFLECTION_TEXTURE = "HasReflectionTexture";
	inline constexpr const char* MATERIAL_COLOR = "material.color";
	inline constexpr const char* MATERIAL_IOR = "material.ior";
	inline constexpr const char* MATERIAL_SHININESS = "material.shininess";
	inline constexpr const char* MATERIAL_USE_SPECULAR = "material.useSpecular";
	inline constexpr const char* MATERIAL_CAST_SHADOW = "material.castShadow";

	inline constexpr const char* MATERIAL_TEXTURE_DIR_SHADOWMAP = "material.texture_dir_shadowmap";
	inline constexpr const char* MATERIAL_TEXTURE_SPOT_SHADOWMAP = "material.texture_spot_shadowmap";

	inline constexpr const char* MATERIAL_PREFIX = "material.";

}


