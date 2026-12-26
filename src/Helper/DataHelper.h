#pragma once
#include "rapidjson/document.h"
#include <fstream>
#include <iostream>
#include "../Renderer/Entity.h"

using namespace std;
using namespace rapidjson;

static class DataHelper
{
public:
	static Document GetJsonDocument(string path);

	static bool ParseJsonDocumentDataToEntity(string path, Entity* entity);


};