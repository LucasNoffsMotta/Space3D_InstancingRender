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
}


