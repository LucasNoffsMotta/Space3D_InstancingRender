#include "SpotLight.h"


SpotLight::SpotLight()
{
}

SpotLight::SpotLight(int index, eLightType type)
{
	this->lightIndex = index;
	this->type = type;
	SetFrustrumProjection();
}


void SpotLight::SetUniforms(Shader& shader)
{
	std::string prefix = BaseLight::SetBaseUniforms(shader);
	shader.SetUniform3fv((prefix + "position").c_str(), this->position);
	shader.SetUniform3fv((prefix + "direction").c_str(), this->direction);
	shader.SetUniformFloat((prefix + "constant").c_str(), this->constant);
	shader.SetUniformFloat((prefix + "linear").c_str(), this->linear);
	shader.SetUniformFloat((prefix + "quadratic").c_str(), this->quadratic);

	shader.SetUniformFloat((prefix + "innerCutoff").c_str(), this->innerCutOff);
	shader.SetUniformFloat((prefix + "outerCutoff").c_str(), this->outerCutoff);
}

eLightType SpotLight::GetLightType()
{
	return this->type;
}


void SpotLight::SetFrustrumProjection()
{
	const float fov = 90.f;
	const float aspect_ratio = 1.f;
	const float near = 0.1f;
	const float far = 100.f;

	FrustrumProjection = glm::perspective(glm::radians(fov), aspect_ratio, near, far);
}


