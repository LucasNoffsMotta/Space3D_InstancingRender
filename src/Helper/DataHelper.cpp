#include "DataHelper.h"

Document DataHelper::GetJsonDocument(string path)
{
    ifstream file(path);

    string json((istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>());

    Document doc;

    doc.Parse(json.c_str());

    if (doc.HasParseError()) {
        cerr << "Error parsing JSON: "
            << doc.GetParseError() << endl;
        return Document();
    }

    return doc;
}

bool DataHelper::ParseJsonDocumentDataToEntity(string path, Entity* entity)
{
    Document doc = GetJsonDocument(path);
    glm::vec3 position;
    
    //Hardcoded for now!
    position.x = doc["positionX"].GetFloat();
    position.y = doc["positionY"].GetFloat();
    position.z = doc["positionZ"].GetFloat();

    glm::vec3 currentPos = entity->GetWorldPosition();

    if (position.x != currentPos.x && position.y != currentPos.y && position.z != currentPos.z)
    {
        entity->SetWorldPosition(position);
        return true;
    }

    return false;
}
