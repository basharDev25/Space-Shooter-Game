// ============================================================
// SPACE SHOOTER - WORKING EXPLOSION VERSION (WITH GAME OVER LOGIC)
// OpenGL + GLFW + GLAD + stb_image
// ============================================================
// ============================================================
// MAIN.CPP
// ------------------------------------------------------------
// نقطة بداية البرنامج.
//
// مسؤول عن:
//
// إنشاء النافذة
// تهيئة OpenGL و GLFW
// تحميل الصور
// إنشاء VAO / VBO
// تشغيل Game Loop
// استدعاء دوال التحديث
// رسم جميع عناصر اللعبة
// تحرير الموارد عند الإغلاق
// ============================================================
#include <stb_image.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cmath>

#include "Entities.h"
#include "Globals.h"
#include "Shader.h"
#include "Texture.h"
#include "Renderer.h"
#include "Collision.h"
#include "Game.h"

// ============================================================
// WINDOW
// ============================================================

const unsigned int WIDTH = 1280;
const unsigned int HEIGHT = 720;




// ============================================================
// MAIN
// ============================================================

int main()
{
	srand((unsigned int)time(0));

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Space Shooter - Game Over System", NULL, NULL);

	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSwapInterval(1);

	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	int screenWidth, screenHeight;
	glfwGetFramebufferSize(window, &screenWidth, &screenHeight);
	glViewport(0, 0, screenWidth, screenHeight);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// ========================================================
	// VAO / VBO
	// ========================================================

	unsigned int VAO, VBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// ========================================================
	// SHADER
	// ========================================================

	unsigned int shaderProgram = createShaderProgram();
	int overrideColorLoc = glGetUniformLocation(shaderProgram, "overrideColor");

	// ========================================================
	// TEXTURES
	// ========================================================

	unsigned int playerTexture = loadTexture("assets/player.png");
	unsigned int enemyTexture = loadTexture("assets/enemy.png");
	unsigned int bulletTexture = loadTexture("assets/laser.png");
	unsigned int explosionTexture = loadTexture("assets/explosion_sheet.png");
	unsigned int backgroundTexture = loadTexture("assets/background.jpg");
	unsigned int flameTexture = loadTexture("assets/flame.png");

	// ========================================================
	// CREATE STARFIELD
	// ========================================================

	for (int i = 0; i < 120; i++)
	{
		Star s;
		s.x = ((rand() % 2000) / 1000.0f) - 1.0f;
		s.y = ((rand() % 2000) / 1000.0f) - 1.0f;
		s.speed = 0.15f + ((rand() % 100) / 500.0f);
		s.size = 0.002f + ((rand() % 100) / 50000.0f);
		stars.push_back(s);
	}

	// ========================================================
	// GAME LOOP
	// ========================================================

	while (!glfwWindowShouldClose(window))
	{
		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		// إدخال إعادة اللعب في حال الخسارة
		if (isGameOver)
		{
			if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
			{
				resetGame();
			}
		}

		if (!isGameOver) // لا يتم تحديث منطق اللعبة إلا إذا كانت اللعبة مستمرة
		{
			if (shakeTime > 0.0f)
			{
				shakeTime -= deltaTime;
				shakeX = ((rand() % 100) / 100.0f - 0.5f) * shakeStrength;
				shakeY = ((rand() % 100) / 100.0f - 0.5f) * shakeStrength;
			}
			else
			{
				shakeX = 0.0f; shakeY = 0.0f;
			}
			updateStars();
			updatePlayer(window);
			spawnBullet();
			// ========================================================
			updateBullets();

			spawnEnemy();

			updateEnemies();

			// ============================================================
			// 🚀 فحص تصادم الرصاص مع طائرات الأعداء (Bullet-Enemy Collision)
			// ============================================================
			checkBulletEnemyCollisions();
			// ============================================================
			checkGameOver();
		}
		updateExplosions();

		cleanupVectors();

		// ====================================================
		// DRAW
		// ====================================================

		glClearColor(0.0f, 0.0f, 0.05f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);

		// إذا انتهت اللعبة نقوم بصبغ الشاشة باللون الأحمر الداكن
		if (isGameOver)
			glUniform4f(overrideColorLoc, 1.0f, 0.3f, 0.3f, 1.0f); // فلتر أحمر للخسارة
		else
			glUniform4f(overrideColorLoc, 1.0f, 1.0f, 1.0f, 1.0f); // الألوان الطبيعية

		// BACKGROUND
		glBindTexture(GL_TEXTURE_2D, backgroundTexture);
		drawSprite(VBO, 0.0f, 0.0f, 1.0f, 1.0f);

		// ENGINE FLAME
		if (!isGameOver)
		{
			float enginePulse = sin(glfwGetTime() * 15.0f) * 0.01f;
			glBlendFunc(GL_SRC_ALPHA, GL_ONE);
			glBindTexture(GL_TEXTURE_2D, flameTexture);
			drawSprite(VBO, playerX, playerY - 0.11f, 0.04f + enginePulse, 0.08f + enginePulse);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		}

		// STARFIELD
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		glBindTexture(GL_TEXTURE_2D, bulletTexture);
		for (auto& s : stars)
		{
			drawSprite(VBO, s.x, s.y, s.size, s.size * 2.0f);
		}
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		// PLAYER (لا يرسم إذا تحطم تماماً أو انتهت اللعبة لإبراز الخسارة)
		if (!isGameOver)
		{
			glBindTexture(GL_TEXTURE_2D, playerTexture);
			drawSprite(VBO, playerX + shakeX, playerY + shakeY, 0.08f, 0.08f);
		}

		// BULLETS
		glBindTexture(GL_TEXTURE_2D, bulletTexture);
		for (auto& bullet : bullets)
		{
			if (!bullet.active) continue;
			glBlendFunc(GL_SRC_ALPHA, GL_ONE);
			drawSprite(VBO, bullet.x, bullet.y - 0.05f, 0.01f, 0.08f);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			drawSprite(VBO, bullet.x, bullet.y, 0.02f, 0.05f);
		}

		// ENEMIES
		glBindTexture(GL_TEXTURE_2D, enemyTexture);
		for (auto& enemy : enemies)
		{
			if (!enemy.active) continue;
			drawSprite(VBO, enemy.x + shakeX, enemy.y + shakeY, 0.07f, 0.07f);
		}

		// EXPLOSIONS
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		glBindTexture(GL_TEXTURE_2D, explosionTexture);
		for (auto& e : explosions)
		{
			if (!e.active) continue;
			drawExplosion(VBO, e.x, e.y, 0.12f, 0.12f, e.frame);
		}
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	// ========================================================
	// CLEANUP
	// ========================================================

	glDeleteTextures(1, &playerTexture);
	glDeleteTextures(1, &enemyTexture);
	glDeleteTextures(1, &bulletTexture);
	glDeleteTextures(1, &explosionTexture);
	glDeleteTextures(1, &backgroundTexture);
	glDeleteTextures(1, &flameTexture);

	glDeleteProgram(shaderProgram);
	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);

	glfwTerminate();
	return 0;
}