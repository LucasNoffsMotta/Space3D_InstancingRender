#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexPos;
layout (location = 3) in mat4 instanceModel;

uniform mat4 lightSpaceMatrix;
uniform mat4 model;
uniform bool useInstanced;

void main()
{
    if (useInstanced)
    {
            gl_Position = lightSpaceMatrix * instanceModel * vec4(aPos, 1.0);
    }


    else
    {
             gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0);
    }
}  