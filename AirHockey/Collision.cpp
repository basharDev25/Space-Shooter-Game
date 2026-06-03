// ============================================================
// COLLISION.CPP
// ------------------------------------------------------------
// ÌÕ ÊÌ ⁄·Ï:
//
// ›Õ’ «· ’«œ„ »Ì‰ «·⁄‰«’—
// Õ–› «·⁄‰«’— €Ì— «·‰‘ÿ… „‰ «·‹ Vectors
// ============================================================

#include "Collision.h"
#include "Globals.h"

#include <algorithm>
bool checkCollision(
    float ax,
    float ay,
    float aw,
    float ah,
    float bx,
    float by,
    float bw,
    float bh)
{
    return
        ax + aw > bx - bw &&
        ax - aw < bx + bw &&
        ay + ah > by - bh &&
        ay - ah < by + bh;
}
void cleanupVectors()
{
    bullets.erase(
        std::remove_if(
            bullets.begin(),
            bullets.end(),
            [](Bullet& b)
            {
                return !b.active;
            }),
        bullets.end());

    enemies.erase(
        std::remove_if(
            enemies.begin(),
            enemies.end(),
            [](Enemy& e)
            {
                return !e.active;
            }),
        enemies.end());

    explosions.erase(
        std::remove_if(
            explosions.begin(),
            explosions.end(),
            [](Explosion& e)
            {
                return !e.active;
            }),
        explosions.end());
}