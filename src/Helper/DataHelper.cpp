#include "DataHelper.h"
#include "ContentManager.h"



//Model positions
const string DataHelper::POSITION_X = "position_x";
const string DataHelper::POSITION_Y = "position_y";
const string DataHelper::POSITION_Z = "position_z";

 const string DataHelper::ROTATION_X = "rotation_x";
 const string DataHelper::ROTATION_Y = "rotation_y";;
 const string DataHelper::ROTATION_Z = "rotation_z";;

// Point Lights
 const string DataHelper::POINT_LIGHT_COLOR_R = "pointlight_color_r";
 const string DataHelper::POINT_LIGHT_COLOR_G = "pointlight_color_g";
 const string DataHelper::POINT_LIGHT_COLOR_B = "pointlight_color_b";

 const string DataHelper::POINT_LIGHT_DIFFUSE_R = "pointlight_diffuse_r";
 const string DataHelper::POINT_LIGHT_DIFFUSE_G = "pointlight_diffuse_g";
 const string DataHelper::POINT_LIGHT_DIFFUSE_B = "pointlight_diffuse_b";

 const string DataHelper::POINT_LIGHT_SPEC_R = "pointlight_spec_r";
 const string DataHelper::POINT_LIGHT_SPEC_G = "pointlight_spec_g";
 const string DataHelper::POINT_LIGHT_SPEC_B = "pointlight_spec_b";

 const string DataHelper::POINT_LIGHT_AMBIENT_R = "pointlight_ambient_r";
 const string DataHelper::POINT_LIGHT_AMBIENT_G = "pointlight_ambient_g";
 const string DataHelper::POINT_LIGHT_AMBIENT_B = "pointlight_ambient_b";

// Dir Light
 const string DataHelper::DIR_LIGHT_COLOR_R = "dirlight_color_r";
 const string DataHelper::DIR_LIGHT_COLOR_G = "dirlight_color_g";
 const string DataHelper::DIR_LIGHT_COLOR_B = "dirlight_color_b";

 const string DataHelper::DIR_LIGHT_DIFFUSE_R = "dirlight_diffuse_r";
 const string DataHelper::DIR_LIGHT_DIFFUSE_G = "dirlight_diffuse_g";
 const string DataHelper::DIR_LIGHT_DIFFUSE_B = "dirlight_diffuse_b";

 const string DataHelper::DIR_LIGHT_SPEC_R = "dirlight_spec_r";
 const string DataHelper::DIR_LIGHT_SPEC_G = "dirlight_spec_g";
 const string DataHelper::DIR_LIGHT_SPEC_B = "dirlight_spec_b";

 const string DataHelper::DIR_LIGHT_AMBIENT_R = "dirlight_ambient_r";
 const string DataHelper::DIR_LIGHT_AMBIENT_G = "dirlight_ambient_g";
 const string DataHelper::DIR_LIGHT_AMBIENT_B = "dirlight_ambient_b";


 const string DataHelper::ENTITIES = "Entities";
 const string DataHelper::POINT_LIGHTS = "PointLights";

 const string ROOT_FOLDER = "D:/Projetos/c++/OpenGL/VoidEngine/res/saved";

Document DataHelper::GetJsonDocument(string path, bool& error)
{
    ifstream file(path);

    string json((istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>());

    Document doc;

    doc.Parse(json.c_str());

    if (doc.HasParseError()) {
        cerr << "JSON Error: "
            << rapidjson::GetParseError_En(doc.GetParseError())
            << endl;

        cerr << "Offset: " << doc.GetErrorOffset() << endl;

        error = true;
        return Document();
    }
    error = false;
    return doc;
}

bool DataHelper::LoadScene(string path, std::unordered_map<int, Entity*> entitiesById)
{
    bool parseError = false;

    Document doc = GetJsonDocument(path, parseError);

    glm::vec3 position;

    if (parseError) return false;
    
    //Hardcoded for now!

    for (auto& it : entitiesById) {
        Entity* ent = it.second;

        const Value& entityData = doc[ENTITIES];
        const Value& entityDataDetails = entityData[std::to_string(ent->GetID())];

        //Idea: Create an abstract class that has the Load / Save functions, and then every entity will implement those receiving a Document obj
        position.x = entityDataDetails[POSITION_X.c_str()].GetFloat();
        position.y = entityDataDetails[POSITION_Y.c_str()].GetFloat();
        position.z = entityDataDetails[POSITION_Z.c_str()].GetFloat();
        ent->SetWorldPosition(position);
    }

    for (int i = 0; i < ContentManager::MAX_POINT_LIGHTS; i++)
    {
        const Value& pointLightData = doc[POINT_LIGHTS];
        const Value& lightDetail = pointLightData[std::to_string(i)];

        //Diff 
        glm::vec3 diff;
        diff.x = lightDetail[POINT_LIGHT_DIFFUSE_R.c_str()].GetFloat();
        diff.y = lightDetail[POINT_LIGHT_DIFFUSE_G.c_str()].GetFloat();
        diff.z = lightDetail[POINT_LIGHT_DIFFUSE_B.c_str()].GetFloat();

        //Spec
        glm::vec3 spec;
        spec.x = lightDetail[POINT_LIGHT_SPEC_R.c_str()].GetFloat();
        spec.y = lightDetail[POINT_LIGHT_SPEC_G.c_str()].GetFloat();
        spec.z = lightDetail[POINT_LIGHT_SPEC_B.c_str()].GetFloat();


        //Color
        glm::vec3 color;
        color.x = lightDetail[POINT_LIGHT_COLOR_R.c_str()].GetFloat();
        color.y = lightDetail[POINT_LIGHT_COLOR_G.c_str()].GetFloat();
        color.z = lightDetail[POINT_LIGHT_COLOR_B.c_str()].GetFloat();

        //Ambient
        glm::vec3 ambient;
        ambient.x = lightDetail[POINT_LIGHT_AMBIENT_R.c_str()].GetFloat();
        ambient.y = lightDetail[POINT_LIGHT_AMBIENT_G.c_str()].GetFloat();
        ambient.z = lightDetail[POINT_LIGHT_AMBIENT_B.c_str()].GetFloat();

        ContentManager::PointLights[i]->SetDiffuse(diff);
        ContentManager::PointLights[i]->SetSpecular(spec);
        ContentManager::PointLights[i]->SetColor(color);
        ContentManager::PointLights[i]->SetAmbient(ambient);
    }

    
    return true;
}

bool DataHelper::SaveScene(std::unordered_map<int, Entity*> entitiesById, string fileName)
{
    StringBuffer sb;
    rapidjson::Writer writer(sb);

    //Serialize every entity!

    writer.StartObject();

    writer.Key(ENTITIES);

    writer.StartObject();

    for (auto& it : entitiesById) {

        Entity* ent = it.second;
        std::string id_str = std::to_string(ent->GetID());
        writer.Key(id_str);

        writer.StartObject();

        writer.Key(POSITION_X.c_str());
        writer.Double(ent->GetWorldPosition().x);


        writer.Key(POSITION_Y.c_str());
        writer.Double(ent->GetWorldPosition().y);


        writer.Key(POSITION_Z.c_str());
        writer.Double(ent->GetWorldPosition().z);
        writer.EndObject();
    }

    writer.EndObject();


    writer.Key(POINT_LIGHTS);
    writer.StartObject();


    for (int i = 0; i < ContentManager::MAX_POINT_LIGHTS; i++)
    {
        writer.Key(std::to_string(i));
        writer.StartObject();

        writer.Key(POINT_LIGHT_COLOR_R);
        writer.Double(ContentManager::PointLights[i]->GetColor().x);

        writer.Key(POINT_LIGHT_COLOR_G);
        writer.Double(ContentManager::PointLights[i]->GetColor().y);

        writer.Key(POINT_LIGHT_COLOR_B);
        writer.Double(ContentManager::PointLights[i]->GetColor().z);


        writer.Key(POINT_LIGHT_DIFFUSE_R);
        writer.Double(ContentManager::PointLights[i]->GetDiffuse().x);

        writer.Key(POINT_LIGHT_DIFFUSE_G);
        writer.Double(ContentManager::PointLights[i]->GetDiffuse().y);

        writer.Key(POINT_LIGHT_DIFFUSE_B);
        writer.Double(ContentManager::PointLights[i]->GetDiffuse().z);


        writer.Key(POINT_LIGHT_SPEC_R);
        writer.Double(ContentManager::PointLights[i]->GetSpecular().x);

        writer.Key(POINT_LIGHT_SPEC_G);
        writer.Double(ContentManager::PointLights[i]->GetSpecular().y);

        writer.Key(POINT_LIGHT_SPEC_B);
        writer.Double(ContentManager::PointLights[i]->GetSpecular().z);


        writer.Key(POINT_LIGHT_AMBIENT_R);
        writer.Double(ContentManager::PointLights[i]->GetAmbient().x);

        writer.Key(POINT_LIGHT_AMBIENT_G);
        writer.Double(ContentManager::PointLights[i]->GetAmbient().y);

        writer.Key(POINT_LIGHT_AMBIENT_B);
        writer.Double(ContentManager::PointLights[i]->GetAmbient().z);

        writer.EndObject();
    }

    writer.EndObject();
    writer.EndObject();

    FILE* fp; 
    fopen_s(&fp, std::string("D:/Projetos/c++/OpenGL/VoidEngine/res/saved/" + fileName).c_str(), "w");
    if (!fp) return false;
  
    fprintf(fp, "%s", sb.GetString());

    std::cout << "SAVING JSON: " << sb.GetString() << std::endl;

    fclose(fp);

    return true;
}
