#include "SceneNode.h"

void SceneNode::SetShaderMap(std::unordered_map<eRenderMode, Shader*>& shaderMap)
{
	this->shaderMap = shaderMap;
}

void SceneNode::SetUpNodeLightsUniforms(Shader* shader)
{
	for (int i = 0; i < Lights.size(); i++)
	{
		if (Lights[i]->GetLightType() != eLightType::Directional)
		{
			Lights[i]->SetUniforms(*shader);
		}

	/*	if (Lights[i]->GetLightType() == eLightType::Spot)
		{
			Lights[i]->SetPosition(ContentManager::Cameras[eCameraMode::Free]->CameraPos);
			Lights[i]->SetDirection(ContentManager::Cameras[eCameraMode::Free]->CameraFront);
		}*/
	}
	
	//Update Dir Light
	ContentManager::GlobalRenderer->FillUboDirLight(*ContentManager::DirectionalLights["0"]);


}

void SceneNode::SetRenderModeOnMainShader(eRenderMode mode, Shader* mainShader)
{
	if (mode == eRenderMode::FullRender)
	{
		renderModeUniforms.fullRender = true;
		renderModeUniforms.debugMode = false;
		renderModeUniforms.depthTest = false;
		renderModeUniforms.lightsOff = false;

		SetRenderModeUniform(mainShader, renderModeUniforms);
		SetUpNodeLightsUniforms(mainShader);
	}

	else if (mode == eRenderMode::DebugMode)
	{
		renderModeUniforms.fullRender = false;
		renderModeUniforms.debugMode = true;
		renderModeUniforms.depthTest = false;
		renderModeUniforms.lightsOff = false;

		SetRenderModeUniform(mainShader, renderModeUniforms);
	}

	else if (mode == eRenderMode::DepthTestMode)
	{
		renderModeUniforms.fullRender = false;
		renderModeUniforms.debugMode = false;
		renderModeUniforms.depthTest = true;
		renderModeUniforms.lightsOff = false;

		SetRenderModeUniform(mainShader, renderModeUniforms);
	}

	else if (mode == eRenderMode::NoLights)
	{
		renderModeUniforms.fullRender = false;
		renderModeUniforms.debugMode = false;
		renderModeUniforms.depthTest = false;
		renderModeUniforms.lightsOff = true;

		SetRenderModeUniform(mainShader, renderModeUniforms);
	}
}

void SceneNode::SetRenderModeUniform(Shader* shader, RenderModeUniforms uniforms)
{
	shader->SetUniformInt(VoidEngine::Helper::UniformConstants::RENDER_MODE_FULL_LIGHTS_REFLECTION, uniforms.fullRender);
	shader->SetUniformInt(VoidEngine::Helper::UniformConstants::RENDER_MODE_DEBUG, uniforms.debugMode);
	shader->SetUniformInt(VoidEngine::Helper::UniformConstants::RENDER_MODE_DEPTH_TEST, uniforms.depthTest);
	shader->SetUniformInt(VoidEngine::Helper::UniformConstants::RENDER_MODE_LIGHTS_OFF, uniforms.lightsOff);
}


Shader* SceneNode::QueryShader(eRenderMode mode)
{
	return nullptr;
}

SceneNode::SceneNode(eHierarchyLevel nodeLevel)
{
	this->level = nodeLevel;
}

void SceneNode::AttatchLight(BaseLight* light)
{
	Lights.push_back(light);
}

void SceneNode::AttatchEntity(Entity * entity)
{
	Entities.push_back(entity);
}

void SceneNode::AttatchChildNode(SceneNode* child)
{
	children.push_back(child);
}

void SceneNode::AttatchController(InputManager* controller)
{
	if (this->Controller == nullptr)
	{
		this->Controller = controller;
	}
}

void SceneNode::RenderNode()
{
	if (level == eHierarchyLevel::SKY_BOX)
	{
		RenderSkyBox(shaderMap[eRenderMode::SkyBox]);
	}

	else if (level == eHierarchyLevel::TRANSLUCID)
	{
		//TODO: This is a fucking mess!
		//Should be a better way of checking if the instancing shader should be activated

		Shader* mainShader = shaderMap[eRenderMode::FullRender];
		mainShader->Activate();
		SetRenderModeOnMainShader(ContentManager::GlobalRenderMode, mainShader);

		//Instancing activation:
		Shader* instancedShader = shaderMap[eRenderMode::FullRender_Instanced];
		instancedShader->Activate();
		SetRenderModeOnMainShader(ContentManager::GlobalRenderMode, instancedShader);
		instancedShader->Desativacte();

		mainShader->Activate();
		RenderTranslucidObjectsNoStenciltest(mainShader);
	}

	else if (level == eHierarchyLevel::NO_STENCIL_TEST)
	{
		Shader* mainShader = shaderMap[eRenderMode::FullRender];
		mainShader->Activate();
		SetRenderModeOnMainShader(ContentManager::GlobalRenderMode, mainShader);

		//Instancing activation:
		Shader* instancedShader = shaderMap[eRenderMode::FullRender_Instanced];
		instancedShader->Activate();
		SetRenderModeOnMainShader(ContentManager::GlobalRenderMode, instancedShader);
		instancedShader->Desativacte();

		mainShader->Activate();
		RenderRegularObjectsNoStencilTest(mainShader);
	}

	else if (level == eHierarchyLevel::STENCIL_TEST)
	{
		Shader* mainShader = shaderMap[eRenderMode::FullRender];
		Shader* stencilMaskShader = shaderMap[eRenderMode::Outline];
		mainShader->Activate();
		SetRenderModeOnMainShader(ContentManager::GlobalRenderMode, mainShader);
		RenderStencilTestOn(mainShader);
		RenderOutlineMask(stencilMaskShader);
	}


	for (int i = 0; i < children.size(); i++)
	{
		children[i]->RenderNode();
	}

}

void SceneNode::SetModelMatrixAndCallDraw(Entity* entity, Shader* shader, glm::vec3 scale)
{
	glm::mat4 modelMatrix = glm::mat4(1);
	modelMatrix = glm::translate(modelMatrix, entity->GetWorldPosition());
	modelMatrix = entity->RotateMatrix(modelMatrix);
	modelMatrix = glm::scale(modelMatrix, entity->GetScale() * scale);
	shader->SetUniformMatrix4fv(VoidEngine::Helper::UniformConstants::MODEL, modelMatrix);
	shader->SetUniform3fv(VoidEngine::Helper::UniformConstants::VIEW_POS, Camera->CameraPos);

	//Set light view matrix for shadow render:
	shader->SetUniformMatrix4fv(VoidEngine::Helper::UniformConstants::DIR_LIGHT_SPACE_MATRIX, ContentManager::DirectionalLights["0"]->GetLightSpaceMatrix());
	shader->SetUniformMatrix4fv(VoidEngine::Helper::UniformConstants::SPOT_LIGHT_SPACE_MATRIX, ContentManager::SpotLights["0"]->CalculateAndGetLightSpaceMatrix());

	entity->Draw(shader);

	if (entity->GetDisplayNormals())
	{
		Shader* normalGeometryShader = ContentManager::Shaders[RenderNormals_GeometryShader];
		normalGeometryShader->Activate();
		normalGeometryShader->SetUniformMatrix4fv(VoidEngine::Helper::UniformConstants::MODEL, modelMatrix);
		entity->Draw(normalGeometryShader);
	}
}


void SceneNode::RenderRegularObjectsNoStencilTest(Shader* shader)
{
	glStencilMask(0x00);

	for (int i = 0; i < Entities.size(); i++)
	{
		Entity* entity = Entities[i];

		if (entity->GetModel()->useInstanced)
		{
			Shader* shaderInstanced = shaderMap[eRenderMode::FullRender_Instanced];
			shaderInstanced->Activate();
			SetModelMatrixAndCallDraw(entity, shaderInstanced, glm::vec3(1));
		}

		else
		{
			shader->Activate();
			SetModelMatrixAndCallDraw(entity, shader, glm::vec3(1));
		}

		entity->Update(Controller);
	}
}

void SceneNode::RenderTranslucidObjectsNoStenciltest(Shader* shader)
{
	glStencilMask(0x00);

	std::map<float, Entity*> orderedEntities = GetOrderedTranslucidEntities();

	for (auto iter = orderedEntities.rbegin(); iter != orderedEntities.rend(); iter++)
	{
		Entity* entity = iter->second;

		if (entity->GetModel()->useInstanced)
		{
			Shader* shaderInstanced = shaderMap[eRenderMode::FullRender_Instanced];
			shaderInstanced->Activate();
			SetModelMatrixAndCallDraw(entity, shaderInstanced, glm::vec3(1));
		}

		else
		{
			shader->Activate();
			SetModelMatrixAndCallDraw(entity, shader, glm::vec3(1));
		}


		entity->Update(Controller);
	}
}


void SceneNode::RenderStencilTestOn(Shader* shader)
{
	glStencilFunc(GL_ALWAYS, 1, 0xFF);
	glStencilMask(0xFF);

	for (int i = 0; i < Entities.size(); i++)
	{
		Entity* entity = Entities[i];

		if (entity->GetModel()->useInstanced)
		{
			Shader* shaderInstanced = shaderMap[eRenderMode::FullRender_Instanced];
			shaderInstanced->Activate();
			SetModelMatrixAndCallDraw(entity, shaderInstanced, glm::vec3(1));
		}

		else
		{
			shader->Activate();
			SetModelMatrixAndCallDraw(entity, shader, glm::vec3(1));
		}

		entity->Update(Controller);
	}
}

void SceneNode::RenderSkyBox(Shader* shader)
{
	glDepthFunc(GL_LEQUAL);
	//glDisable(GL_CULL_FACE);

	for (int i = 0; i < Entities.size(); i++)
	{
		Entity* entity = Entities[i];
		entity->Draw(shader);
	}

	glDepthFunc(GL_LESS);
	//glEnable(GL_CULL_FACE);
}

void SceneNode::RenderOutlineMask(Shader* shader)
{
	glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
	glStencilMask(0x00);
	glDisable(GL_DEPTH_TEST);

	shader->Activate();
	for (int i = 0; i < Entities.size(); i++)
	{
		Entity* entity = Entities[i];
		if (!entity->GetOutiline() || entity->GetModel()->useInstanced) continue;
		SetModelMatrixAndCallDraw(entity, shader, glm::vec3(1.01));
	}

	glStencilMask(0xFF);
	glStencilFunc(GL_ALWAYS, 1, 0xFF);
	glEnable(GL_DEPTH_TEST);
}

void SceneNode::RenderWired(Shader* shader)
{
	//
}

void SceneNode::SetViewMatrixOnEnviromentMap(glm::mat4& modelView)
{
	ContentManager::GlobalRenderer->FillUboMatricesView(modelView);
}

//This is horrible! Need to think a better way of switching cameras
void SceneNode::SetViewMatrixOnFirstPersonCamera()
{
	glm::mat4 view = glm::mat4(1);
	view = Camera->Update(ContentManager::Controllers["main"]);
	ContentManager::GlobalRenderer->FillUboMatricesView(view);
}

void SceneNode::SetViewMatrix(eCameraMode mode)
{
	switch (mode)	
	{
	case eCameraMode::Free:
		SetViewMatrixOnFirstPersonCamera();
		break;
	case TopDown:
		SetViewMatrixOnTopDownCamera();
		break;
	case Attached:
		break;
	case Paused:
		break;
	case EnviromentMap:
		break;
	default:
		break;
	}
}

void SceneNode::SetViewMatrixOnTopDownCamera()
{
	glm::mat4 view = glm::mat4(1);
	Camera->CameraPos.x = ContentManager::Cameras[eCameraMode::Free]->CameraPos.x;
	Camera->CameraPos.z = ContentManager::Cameras[eCameraMode::Free]->CameraPos.z;
	Camera->CameraPos.x = ContentManager::Cameras[eCameraMode::Free]->CameraPos.x;
	Camera->CameraPos.z = ContentManager::Cameras[eCameraMode::Free]->CameraPos.z;
	Camera->CalculateDirectionYawOnly(ContentManager::Cameras[eCameraMode::Free]->Yaw);
	view = Camera->CalculateView();
	ContentManager::GlobalRenderer->FillUboMatricesView(view);
}


void SceneNode::SetProjectionMatrix(glm::mat4& projection)
{
	ContentManager::GlobalRenderer->FillUboMatricesProjection(projection);
}

std::map<float, Entity*> SceneNode::GetOrderedTranslucidEntities()
{
	std::vector<Entity*> translucidGroup;
	std::map<float, Entity*> orderedMap;

	for (auto entity : Entities)
	{
		if (entity->GetIsTranslucid())
		{
			translucidGroup.push_back(entity);
		}
	}

	for (int i = 0; i < translucidGroup.size(); i++)
	{
		float distance = glm::length(Camera->CameraPos - translucidGroup[i]->GetWorldPosition());
		orderedMap[distance] = translucidGroup[i];
	}

	return orderedMap;
}

void SceneNode::UpdateController()
{
	Controller->GetMouseScreenPos();
	Controller->GetInput();
}

void SceneNode::UpdateNode(eCameraMode mode)
{
	Camera = ContentManager::Cameras[mode];
	SetViewMatrix(mode);
	RenderNode();
}

