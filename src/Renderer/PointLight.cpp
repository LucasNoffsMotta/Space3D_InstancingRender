#include "PointLight.h"


float& PointLight::GetConstant()
{
	return this->constant;
}

float& PointLight::GetLinear()
{
	return this->linear;
}

float& PointLight::GetQuadratic()
{
	return this->quadratic;
}

PointLight::PointLight(int index, eLightType type)
{
	this->lightIndex = index;
	this->type = type;
	SetFrustrumProjection();
}

void PointLight::SetUniforms(Shader& shader)
{
	std::string prefix = BaseLight::SetBaseUniforms(shader);
	shader.SetUniform3fv((prefix + "position").c_str(), this->position);
	shader.SetUniformFloat((prefix + "constant").c_str(), this->constant);
	shader.SetUniformFloat((prefix + "linear").c_str(), this->linear);
	shader.SetUniformFloat((prefix + "quadratic").c_str(), this->quadratic);
}

eLightType PointLight::GetLightType()
{
	return this->type;
}


void PointLight::SetFrustrumProjection()
{
	const float fov = 45.f;
	const float aspect_ratio = 1.f;
	const float near = 0.1f;
	const float far = 100.f;

	FrustrumProjection = glm::perspective(glm::radians(fov), aspect_ratio, near, far);
}
