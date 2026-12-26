#pragma once

#include "Texture.h"
#include <unordered_map>
#include <glm/glm.hpp>


static class ShadowMapManager
{
public:

	std::vector<Texture*> ShadowMaps;
	
	static std::vector<glm::vec4> GetCameraFrustrumCornersWorldSpace(const glm::mat4& proj, const glm::mat4& view);

	static glm::mat4 GetLightViewBasedOnFrustrumCenter(std::vector<glm::vec4>& frustrumCorners, glm::vec3 lightDir);

	static glm::mat4 GetDirLightSpaceMatrix(glm::mat4& lightView, std::vector<glm::vec4>& frustrumCorners);

};
