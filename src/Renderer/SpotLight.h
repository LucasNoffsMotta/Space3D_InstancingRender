#pragma once

#include "BaseLight.h"

class SpotLight : public BaseLight
{
private:

	float constant = 1.f;
	float linear = 0.0014f;
	float quadratic = 0.000007f;
	float innerCutOff = glm::cos(glm::radians(15.5f));
	float outerCutoff = glm::cos(glm::radians(35.0f));
	bool update = true;
	float linearUpdateRatio = 0.0003;
	float quadraticUpdateRatio = 0.00007;

public:
	SpotLight();
	SpotLight(int index, eLightType type);
	void SetUniforms(Shader& shader) override;
	eLightType GetLightType() override;
	void SetFrustrumProjection() override;
	void Update();
	float& GetLinear() { return this->linear; }
	float& GetQuadratic() { return this->quadratic; }
};

