// ============================================================
// GLOBALS.H
// ------------------------------------------------------------
// ÊÚÑíİ ÌãíÚ ÇáãÊÛíÑÇÊ ÇáÚÇáãíÉ ÇáãÓÊÎÏãÉ İí ÇááÚÈÉ.
//
// íÊã ÇÓÊÎÏÇã extern åäÇ İŞØ.
//
// ÇáŞíã ÇáİÚáíÉ ãæÌæÏÉ ÏÇÎá Globals.cpp
// ============================================================
#include <vector>
#include "Entities.h"

extern float playerX;
extern float playerY;

extern float deltaTime;
extern float lastFrame;

extern float playerVelocity;
extern float playerAcceleration;
extern float playerFriction;

extern float maxPlayerSpeed;
extern float bulletSpeed;

extern float enemySpawnTimer;
extern float enemySpawnDelay;

extern float bulletSpawnTimer;
extern float bulletSpawnDelay;

extern int score;

extern int passedEnemiesCount;
extern int playerCollisionsCount;
extern bool isGameOver;

extern std::vector<Bullet> bullets;
extern std::vector<Enemy> enemies;
extern std::vector<Explosion> explosions;
extern std::vector<Star> stars;

extern float backgroundScroll;
extern float backgroundSpeed;

extern float shakeTime;
extern float shakeStrength;

extern float shakeX;
extern float shakeY;