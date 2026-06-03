#pragma once

// ============================================================
// ENTITIES.H
// ------------------------------------------------------------
// íÍÊæí Úáì ÌãíÚ ÇáßÇÆäÇÊ ÇáãÓÊÎÏãÉ İí ÇááÚÈÉ:
//
// Bullet     -> ÇáÑÕÇÕ
// Enemy      -> ÇáÃÚÏÇÁ
// Explosion  -> ÇáÇäİÌÇÑÇÊ
// Star       -> äÌæã ÇáÎáİíÉ
//
// åĞÇ Çáãáİ íÍÊæí İŞØ Úáì Structs.
// ============================================================
struct Bullet
{
    float x, y;
    bool active;
};

struct Enemy
{
    float x, y;
    float speed;
    bool active;
};

struct Explosion
{
    float x, y;
    int frame;
    float timer;
    bool active;
};

struct Star
{
    float x;
    float y;
    float speed;
    float size;
};