#pragma once
// ============================================================
// GAME.H
// ------------------------------------------------------------
// ÊÚÑíİ ÌãíÚ ÏæÇá ãäØŞ ÇááÚÈÉ.
//
// ÍÑßÉ ÇááÇÚÈ
// ÅØáÇŞ ÇáÑÕÇÕ
// ÅäÔÇÁ ÇáÃÚÏÇÁ
// ÊÍÏíË ÇáÇäİÌÇÑÇÊ
// İÍÕ Game Over
// ============================================================
void resetGame();
void updateStars();
#include <GLFW/glfw3.h>
void updatePlayer(GLFWwindow* window);
void spawnBullet();
void updateBullets();
void spawnEnemy();
void updateEnemies();
void checkBulletEnemyCollisions();
void updateExplosions();
void checkGameOver();