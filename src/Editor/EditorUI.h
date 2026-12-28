#pragma once

#include "../Helper/ContentManager.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "../Renderer/Entity.h"
#include "../Helper/DataHelper.h"
#include "../Helper/TimeHelper.h"


/// <summary>
/// Interface with ImGui API
/// </summary>
static class EditorUI
{
public:

	//Lifecycle
	static void InitUI();
	static void ShowMainMenu();
	static void ShowExampleMenuFile();
	static void StartUIFrame();
	static void EndUIFrame();
	static void ClearResources();

	//Point / Dir / Spot Light
	static void CreateLightColorOptions(std::string id, glm::vec3& rgb);
	static void CreateLightDiffuseOptions(std::string id, glm::vec3& rgb);
	static void CreateLightSpecularOptions(std::string id, glm::vec3& rgb);
	static void CreateLightAmbientOptions(std::string id, glm::vec3& rgb);
	static void CreateLightLinearAttenuationOption(std::string id, float& linear, int index);
	static void CreateLightQuadraticAttenuationOption(std::string id, float& quadratic, int index);

	//DirLight
	static void CreateLightDirectionOptions(std::string id);



	//Entities
	static void CreateEntitiesSelectionOptions();
	static void CreateMeshReflectiveSliderOptions(Entity* entity);
	static void CreateRotateEntityOptions(Entity* entity);
	static void ShowEntityNormals(Entity* entity);
	static void ScaleEntity(Entity* entity);

	//Camera
	static void CreateCameraOptions();

	//Show info
	static void ShowAppInfo();
	static void ShowMainMenuBar();


	///Style
	static void SetUpStyle();
};