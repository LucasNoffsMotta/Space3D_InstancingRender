#include "DataHelper.h"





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

Document DataHelper::GetJsonDocument(string path, bool& error)
{
    ifstream file(path);

    string json((istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>());

    Document doc;

    doc.Parse(json.c_str());

    if (doc.HasParseError()) {
        cerr << "Error parsing JSON: "
            << doc.GetParseError() << endl;
        error = true;
        return Document();
    }
    error = false;
    return doc;
}

bool DataHelper::ParseJsonDocumentDataToEntity(string path, std::unordered_map<int, Entity*> entitiesById)
{
    bool parseError = false;

    Document doc = GetJsonDocument(path, parseError);
    glm::vec3 position;

    if (parseError) return false;
    
    

    //Hardcoded for now!

    for (auto& it : entitiesById) {
        Entity* ent = it.second;

        const Value& entityData = doc[std::to_string(ent->GetID())];

        //Idea: Create an abstract class that has the Load / Save functions, and then every entity will implement those receiving a Document obj
        position.x = entityData[POSITION_X.c_str()].GetFloat();
        position.y = entityData[POSITION_Y.c_str()].GetFloat();
        position.z = entityData[POSITION_Z.c_str()].GetFloat();
        ent->SetWorldPosition(position);
    }
    
    return true;
}

bool DataHelper::SaveScene(std::unordered_map<int, Entity*> entitiesById)
{
    StringBuffer sb;
    rapidjson::Writer writer(sb);

    //Serialize every entity!

    writer.StartObject();

    for (auto& it : entitiesById) {

        Entity* ent = it.second;
        std::string id_str = std::to_string(ent->GetID());
        writer.Key(id_str);

        writer.StartObject();

        writer.Key(POSITION_X.c_str());
        writer.Double(ent->GetWorldPosition().x);


        writer.Key(POSITION_Y.c_str());
        writer.Double(ent->GetWorldPosition().x);


        writer.Key(POSITION_Z.c_str());
        writer.Double(ent->GetWorldPosition().x);
        writer.EndObject();
    }

    writer.EndObject();


    FILE* fp; 
    fopen_s(&fp, "D:/Projetos/c++/OpenGL/VoidEngine/res/saved/scene.json", "w");
    if (!fp) return false;
  
    fprintf(fp, "%s", sb.GetString());

    std::cout << "SAVING JSON: " << sb.GetString() << std::endl;

    fclose(fp);

    return true;
}
