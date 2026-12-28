#include "Mesh.h"
#include "Model.h"
#include "../Helper/ContentManager.h"
#include "../Helper/UniformConstants.h"

void Mesh::setupMesh(int layouts)
{
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
		&indices[0], GL_STATIC_DRAW);


	// vertex positions
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

	if (layouts == 1)
	{
		glBindVertexArray(0);
		return;
	}

	// vertex normals
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));

	if (layouts == 2)
	{
		glBindVertexArray(0);
		return;
	}

	// vertex texture coords
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));

	if (layouts == 3)
	{
		glBindVertexArray(0);
		return;
	}
}

int Mesh::GetVAO()
{
	return VAO;
}

Material& Mesh::GetMaterial()
{
	return this->material;
}

Mesh::Mesh()
{
}

Mesh::Mesh(std::string mName, std::vector<Vertex>& vertices, std::vector<unsigned int>& indices, std::vector<Texture>& textures, glm::vec4& color, float shininess, float ior, int primitive, int layouts)
{
	this->primitive = primitive;
	this->vertices = vertices;
	this->indices = indices;
	this->material = Material(textures, color, shininess, ior);
	this->meshName = mName;
	setupMesh(layouts);
}

///TODO: Ongoing -> REFACTORING THIS
void Mesh::Draw(Shader& shader, bool useInstanced, int instancedAmmount)
{
	unsigned int diffuseNr = 1;
	unsigned int specularNr = 1;

	shader.Activate();

	shader.SetUniformInt(VoidEngine::Helper::UniformConstants::HAS_TEXTURE, material.hasTexture);
	shader.SetUniformInt(VoidEngine::Helper::UniformConstants::MATERIAL_USE_COLOR, material.useColor);
	shader.SetUniformInt(VoidEngine::Helper::UniformConstants::HAS_REFLECTION_TEXTURE, material.hasReflection);
	shader.SetUniform4fv(VoidEngine::Helper::UniformConstants::MATERIAL_COLOR, material.color);
	shader.SetUniformFloat(VoidEngine::Helper::UniformConstants::MATERIAL_IOR, 0.5f);
	shader.SetUniformFloat(VoidEngine::Helper::UniformConstants::MATERIAL_SHININESS, material.shininess);
	shader.SetUniformInt(VoidEngine::Helper::UniformConstants::MATERIAL_USE_SPECULAR, material.useSpecular);
	shader.SetUniformInt(VoidEngine::Helper::UniformConstants::MATERIAL_CAST_SHADOW, material.castShadow);

	for (unsigned int i = 0; i < material.textures.size(); i++)
	{
		material.textures[i].ActiveTextureUnit(i);
		material.textures[i].BindTexture();
		std::string number;
		std::string name = material.textures[i].TextureTypeToUniform(material.textures[i].type);

		if (material.textures[i].type == eTextureType::Diffuse)
		{
			number = std::to_string(diffuseNr++);
		}

		else if (material.textures[i].type == eTextureType::Specular)
		{
			number = std::to_string(specularNr++);
		}

		else if (material.textures[i].type == eTextureType::DirLight_ShadowMap)
		{
			shader.SetUniformInt(VoidEngine::Helper::UniformConstants::MATERIAL_TEXTURE_DIR_SHADOWMAP, i);
		}


		else if (material.textures[i].type == eTextureType::SpotLight_ShadowMap)
		{
			shader.SetUniformInt(VoidEngine::Helper::UniformConstants::MATERIAL_TEXTURE_SPOT_SHADOWMAP, i);
		}


		else if (material.textures[i].type == eTextureType::Diffuse_CubeMap)
		{
			shader.SetUniformInt((VoidEngine::Helper::UniformConstants::MATERIAL_PREFIX + name).c_str(), i);
			continue;
		}

		shader.SetUniformInt((VoidEngine::Helper::UniformConstants::MATERIAL_PREFIX + name + number).c_str(), i);
	}

	glBindVertexArray(VAO);

	if (useInstanced)
	{
		glDrawElementsInstanced(primitive, static_cast<unsigned int>(indices.size()), GL_UNSIGNED_INT, 0, instancedAmmount);
	}

	else
	{
		glDrawElements(primitive, indices.size(), GL_UNSIGNED_INT, 0);
	}

	glBindVertexArray(0);

	//Very important: Had a anoying bug with textures not being rendered due to that. It is important to reset the shader uniform flag to default after changing it inside a conditional clausule. 
	//The objects share the same shader program, so if a shader uniform flag is changed between frames, the next object can receive a "dirt" shader

	//RESET ALL CONFIG TO DEFAULT (CLEAN THE SHADER PROGRAM)
	shader.SetUniformInt(VoidEngine::Helper::UniformConstants::HAS_REFLECTION_TEXTURE, 0);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, 0);

}
