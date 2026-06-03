
// ============================================================
// SHADER.CPP
// ------------------------------------------------------------
// íÍÊæí Úáì:
//
// Vertex Shader
// Fragment Shader
//
// æÏæÇá:
// createShaderProgram()
// checkShader()
// ============================================================

#include "Shader.h"

#include <glad/glad.h>
#include <iostream>

const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

void main()
{
    gl_Position = vec4(aPos, 0.0, 1.0);
    TexCoord = aTexCoord;
}
)";

const char* fragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D texture1;
uniform vec4 overrideColor;

void main()
{
    vec4 color = texture(texture1, TexCoord);

    if(color.r < 0.08 && color.g < 0.08 && color.b < 0.08)
    {
        discard;
    }

    FragColor = color * overrideColor;
}
)";
void checkShader(unsigned int shader)
{
    int success;
    char infoLog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        glGetShaderInfoLog(shader, 512, NULL, infoLog);

        std::cout << "Shader Error:\n"
            << infoLog
            << std::endl;
    }
}
unsigned int createShaderProgram()
{
    unsigned int vertexShader =
        glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(
        vertexShader,
        1,
        &vertexShaderSource,
        NULL);

    glCompileShader(vertexShader);

    checkShader(vertexShader);

    unsigned int fragmentShader =
        glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(
        fragmentShader,
        1,
        &fragmentShaderSource,
        NULL);

    glCompileShader(fragmentShader);

    checkShader(fragmentShader);

    unsigned int shaderProgram =
        glCreateProgram();

    glAttachShader(
        shaderProgram,
        vertexShader);

    glAttachShader(
        shaderProgram,
        fragmentShader);

    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}