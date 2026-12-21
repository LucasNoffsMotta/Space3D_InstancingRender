#include "DirectionalLight.h"
#include "Entity.h"

DirectionalLight::DirectionalLight(int index, eLightType type)
{
	color = glm::vec3(0.001f, 0.001f, 0.05f);
	this->lightIndex = index;
	this->type = type;
	SetFrustrumProjection();
}

void DirectionalLight::SetDirection(glm::vec3& dir)
{
	this->direction = dir;
}

void DirectionalLight::SetAmbient(glm::vec3& ambient)
{
	this->ambient = ambient;
}

void DirectionalLight::SetDiffuse(glm::vec3& diff)
{
	this->diffuse = diff;
}

void DirectionalLight::SetSpecular(glm::vec3& spec)
{
	this->specular = spec;
}


void DirectionalLight::SetFrustrumProjection()
{
	FrustrumProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, 1.f, 20.5f);
}


eLightType DirectionalLight::GetLightType()
{
	return this->type;
}

void DirectionalLight::SetUniforms(Shader& shader) 
{
	std::string prefix = BaseLight::SetBaseUniforms(shader);
	shader.SetUniform3fv((prefix + "direction").c_str(), this->direction);
}
