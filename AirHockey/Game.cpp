// ============================================================
// GAME.CPP
// ------------------------------------------------------------
// ÌÕ ÊÌ ⁄·Ï „‰ÿﬁ «··⁄»… »«·ﬂ«„·:
//
// resetGame()
// updateStars()
// updatePlayer()
// spawnBullet()
// updateBullets()
// spawnEnemy()
// updateEnemies()
// checkBulletEnemyCollisions()
// updateExplosions()
// checkGameOver()
//
// ·« ÌÕ ÊÌ ⁄·Ï √Ì √Ê«„— —”„.
// ============================================================

#include "Game.h"
#include "Globals.h"
#include <cstdlib>
#include <GLFW/glfw3.h>

#include <cmath>
#include <iostream>
#include "Collision.h"
void resetGame()
{
    score = 0;

    passedEnemiesCount = 0;
    playerCollisionsCount = 0;

    playerX = 0.0f;
    playerVelocity = 0.0f;

    isGameOver = false;

    enemies.clear();
    bullets.clear();
    explosions.clear();

    bulletSpawnTimer = 0.0f;
}

void updateStars()
{
    for (auto& s : stars)
    {
        s.y -= s.speed * deltaTime;

        if (s.y < -1.1f)
        {
            s.y = 1.1f;
            s.x = ((rand() % 2000) / 1000.0f) - 1.0f;
        }
    }
}

void updatePlayer(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        playerVelocity -= playerAcceleration * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        playerVelocity += playerAcceleration * deltaTime;

    playerVelocity -= playerVelocity * playerFriction * deltaTime;

    if (playerVelocity > maxPlayerSpeed)
        playerVelocity = maxPlayerSpeed;

    if (playerVelocity < -maxPlayerSpeed)
        playerVelocity = -maxPlayerSpeed;

    playerX += playerVelocity * deltaTime;

    if (playerX > 0.9f)
        playerX = 0.9f;

    if (playerX < -0.9f)
        playerX = -0.9f;
}

void spawnBullet()
{
    bulletSpawnTimer += deltaTime;

    if (bulletSpawnTimer >= bulletSpawnDelay)
    {
        Bullet bullet;

        bullet.x = playerX;
        bullet.y = playerY + 0.08f;

        bullet.active = true;

        bullets.push_back(bullet);

        bulletSpawnTimer = 0.0f;
    }
}
void updateBullets()
{
    for (auto& bullet : bullets)
    {
        if (!bullet.active)
            continue;

        bullet.y += bulletSpeed * deltaTime;

        if (bullet.y > 1.2f)
            bullet.active = false;
    }
}

void spawnEnemy()
{
    enemySpawnTimer += deltaTime;

    if (enemySpawnTimer >= enemySpawnDelay)
    {
        Enemy enemy;

        enemy.x =
            ((rand() % 1800) / 1000.0f) - 0.9f;

        enemy.y = 1.1f;

        enemy.speed = 0.4f;
        enemy.active = true;

        enemies.push_back(enemy);

        enemySpawnTimer = 0.0f;
    }
}
void updateEnemies()
{
    for (auto& enemy : enemies)
    {
        if (!enemy.active)
            continue;

        enemy.y -= enemy.speed * deltaTime;

        enemy.x +=
            sin(glfwGetTime() * 3.0f +
                enemy.y * 5.0f)
            * 0.35f
            * deltaTime;

        if (enemy.y < -1.1f)
        {
            enemy.active = false;

            passedEnemiesCount++;

            std::cout
                << "Passed Planes: "
                << passedEnemiesCount
                << "/8"
                << std::endl;
        }

        if (checkCollision(
            playerX,
            playerY,
            0.08f,
            0.08f,

            enemy.x,
            enemy.y,
            0.07f,
            0.07f))
        {
            enemy.active = false;

            playerCollisionsCount++;

            std::cout
                << "Player Collisions: "
                << playerCollisionsCount
                << "/4"
                << std::endl;

            Explosion e;

            e.x = enemy.x;
            e.y = enemy.y;

            e.frame = 0;
            e.timer = 0.0f;
            e.active = true;

            explosions.push_back(e);

            shakeTime = 0.3f;
            shakeStrength = 0.03f;
        }
    }
}

void checkBulletEnemyCollisions()
{
    for (auto& bullet : bullets)
    {
        if (!bullet.active)
            continue;

        for (auto& enemy : enemies)
        {
            if (!enemy.active)
                continue;

            if (checkCollision(
                bullet.x,
                bullet.y,
                0.02f,
                0.05f,

                enemy.x,
                enemy.y,
                0.07f,
                0.07f))
            {
                bullet.active = false;
                enemy.active = false;

                score += 10;

                std::cout
                    << "Enemy Destroyed! Score: "
                    << score
                    << std::endl;

                Explosion e;

                e.x = enemy.x;
                e.y = enemy.y;

                e.frame = 0;
                e.timer = 0.0f;
                e.active = true;

                explosions.push_back(e);

                break;
            }
        }
    }
}
void updateExplosions()
{
    for (auto& e : explosions)
    {
        if (!e.active)
            continue;

        e.timer += deltaTime;

        if (e.timer >= 0.06f)
        {
            e.frame++;
            e.timer = 0.0f;
        }

        if (e.frame >= 17)
            e.active = false;
    }
}
void checkGameOver()
{
    if (passedEnemiesCount >= 8 ||
        playerCollisionsCount >= 4)
    {
        isGameOver = true;

        std::cout
            << "GAME OVER! Press 'R' to Restart."
            << std::endl;
    }
}