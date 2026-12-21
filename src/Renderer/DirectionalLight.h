#pragma once

#include "BaseLight.h"


class DirectionalLight : public BaseLight
{

public:
	DirectionalLight(int index, eLightType type);
	void SetDirection(glm::vec3& dir);
	void SetAmbient(glm::vec3& ambient);
	void SetDiffuse(glm::vec3& diff);
	void SetSpecular(glm::vec3& spec);
	void SetFrustrumProjection() override;

	void SetUniforms(Shader& shader) override;
	eLightType GetLightType() override;
};