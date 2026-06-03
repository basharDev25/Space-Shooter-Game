#pragma once
// ============================================================
// RENDERER.H
// ------------------------------------------------------------
//  ⁄—Ì› Ã„Ì⁄ œÊ«· «·—”„.
//
// drawSprite()
// drawExplosion()
// framebuffer_size_callback()
// ============================================================
struct GLFWwindow;

void drawSprite(
    unsigned int VBO,
    float x,
    float y,
    float width,
    float height);

void drawExplosion(
    unsigned int VBO,
    float x,
    float y,
    float width,
    float height,
    int frame);

void framebuffer_size_callback(
    GLFWwindow* window,
    int width,
    int height);