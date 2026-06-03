
// ============================================================
// GLOBALS.CPP
// ------------------------------------------------------------
// ÌÕ ÊÌ ⁄·Ï «·ﬁÌ„ «·›⁄·Ì… ··„ €Ì—«  «·⁄«·„Ì….
//
// Ã„Ì⁄ «·„ €Ì—«  «·„⁄—›… ›Ì Globals.h Ì „ ≈‰‘«ƒÂ« Â‰«.
// ============================================================

#include "Globals.h"

float playerX = 0.0f;
float playerY = -0.82f;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float playerVelocity = 0.0f;
float playerAcceleration = 5.0f;
float playerFriction = 4.0f;

float maxPlayerSpeed = 1.8f;
float bulletSpeed = 2.8f;

float enemySpawnTimer = 0.0f;
float enemySpawnDelay = 1.8f;

float bulletSpawnTimer = 0.0f;
float bulletSpawnDelay = 0.15f;

int score = 0;

int passedEnemiesCount = 0;
int playerCollisionsCount = 0;
bool isGameOver = false;

std::vector<Bullet> bullets;
std::vector<Enemy> enemies;
std::vector<Explosion> explosions;
std::vector<Star> stars;

float backgroundScroll = 0.0f;
float backgroundSpeed = 0.15f;

float shakeTime = 0.0f;
float shakeStrength = 0.0f;

float shakeX = 0.0f;
float shakeY = 0.0f;