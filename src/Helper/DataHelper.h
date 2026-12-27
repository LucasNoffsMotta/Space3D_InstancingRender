#pragma once
#define RAPIDJSON_HAS_STDSTRING  1

#include <fstream>
#include <iostream>
#include "../Renderer/Entity.h"
#include <unordered_map>
#include <rapidjson/filewritestream.h>
#include <rapidjson/writer.h>
#include <rapidjson/document.h>
#include <rapidjson/prettywriter.h>
#include <rapidjson/error/en.h>



using namespace std;
using namespace rapidjson;

static class DataHelper
{
private:

	//Model positions
	static const string POSITION_X;
	static const string POSITION_Y;
	static const string POSITION_Z;

	static const string ROTATION_X;
	static const string ROTATION_Y;
	static const string ROTATION_Z;

	// Point Lights
	static const string POINT_LIGHT_COLOR_R;
	static const string POINT_LIGHT_COLOR_G;
	static const string POINT_LIGHT_COLOR_B;

	static const string POINT_LIGHT_DIFFUSE_R;
	static const string POINT_LIGHT_DIFFUSE_G;
	static const string POINT_LIGHT_DIFFUSE_B;

	static const string POINT_LIGHT_SPEC_R;
	static const string POINT_LIGHT_SPEC_G;
	static const string POINT_LIGHT_SPEC_B;

	static const string POINT_LIGHT_AMBIENT_R;
	static const string POINT_LIGHT_AMBIENT_G;
	static const string POINT_LIGHT_AMBIENT_B;

	// Dir Light
	static const string DIR_LIGHT_COLOR_R;
	static const string DIR_LIGHT_COLOR_G;
	static const string DIR_LIGHT_COLOR_B;

	static const string DIR_LIGHT_DIFFUSE_R;
	static const string DIR_LIGHT_DIFFUSE_G;
	static const string DIR_LIGHT_DIFFUSE_B;

	static const string DIR_LIGHT_SPEC_R;
	static const string DIR_LIGHT_SPEC_G;
	static const string DIR_LIGHT_SPEC_B;

	static const string DIR_LIGHT_AMBIENT_R;
	static const string DIR_LIGHT_AMBIENT_G;
	static const string DIR_LIGHT_AMBIENT_B;

	static const string ENTITIES;
	static const string POINT_LIGHTS;

	static const string ROOT_FOLDER;

public:
	static Document GetJsonDocument(string path, bool& success);

	static bool LoadScene(string path, std::unordered_map<int, Entity*> entitiesById);

	static bool SaveScene(std::unordered_map<int, Entity*> entitiesById, string fileName);


};