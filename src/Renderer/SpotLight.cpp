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
	Update();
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

void SpotLight::Update()
{
	if (update)
	{
		this->linear += linearUpdateRatio;
		this->quadratic += quadraticUpdateRatio;

		if (this->linear >= 0.22f)
		{
			this->linear = 0.22f;
			linearUpdateRatio *= -1;
		}

		if (this->linear <= 0.0014f)
		{
			this->linear = 0.0014f;
			linearUpdateRatio *= -1;
		}
		
		if (this->quadratic >= 0.20f)
		{
			this->quadratic = 0.20f;
			quadraticUpdateRatio *= -1;
		}

		if (this->quadratic <= 0.000007f)
		{
			this->quadratic = 0.000007f;
			quadraticUpdateRatio *= -1;
		}

		//srand(static_cast<unsigned int>(glfwGetTime())); // initialize random seed

		//float linearVariation = (float)(rand()) / (float)(RAND_MAX);
		//float quadraticVariation = (float)(rand()) / (float)(RAND_MAX);
		/*bool increase = rand() & 1;

		if (increase)
		{
			linearVariation *= 1;
			quadraticVariation *= 1;
		}

		else
		{
			linearVariation *= -1;
			quadraticVariation *= -1;
		}*/
		//linearUpdateRatio += linearVariation;
		//quadraticUpdateRatio += quadraticVariation;
	}
}


