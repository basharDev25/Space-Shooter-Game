// ============================================================
// RENDERER.CPP
// ------------------------------------------------------------
// ÌÕ ÊÌ ⁄·Ï Ã„Ì⁄ ⁄„·Ì«  «·—”„:
//
// —”„ Sprite
// —”„ Frames «·«‰›Ã«—
//  ÕœÌÀ Viewport ⁄‰œ  €ÌÌ— ÕÃ„ «·‰«›–…
// ============================================================


#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Renderer.h"
void drawSprite(
    unsigned int VBO,
    float x,
    float y,
    float width,
    float height)
{
    float vertices[] =
    {
        x - width, y - height, 0.0f, 0.0f,
        x + width, y - height, 1.0f, 0.0f,
        x + width, y + height, 1.0f, 1.0f,

        x + width, y + height, 1.0f, 1.0f,
        x - width, y + height, 0.0f, 1.0f,
        x - width, y - height, 0.0f, 0.0f
    };

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_DYNAMIC_DRAW);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        6);
}

void drawExplosion(
    unsigned int VBO,
    float x,
    float y,
    float width,
    float height,
    int frame)
{
    const int columns = 5;
    const int rows = 4;

    float frameWidth =
        1.0f / columns;

    float frameHeight =
        1.0f / rows;

    int column =
        frame % columns;

    int row =
        frame / columns;

    float uMin =
        column * frameWidth;

    float uMax =
        uMin + frameWidth;

    float vMax =
        1.0f - (row * frameHeight);

    float vMin =
        vMax - frameHeight;

    float vertices[] =
    {
        x - width, y - height, uMin, vMin,
        x + width, y - height, uMax, vMin,
        x + width, y + height, uMax, vMax,

        x + width, y + height, uMax, vMax,
        x - width, y + height, uMin, vMax,
        x - width, y - height, uMin, vMin
    };

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_DYNAMIC_DRAW);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        6);
}

void framebuffer_size_callback(
    GLFWwindow* window,
    int width,
    int height)
{
    glViewport(
        0,
        0,
        width,
        height);
}