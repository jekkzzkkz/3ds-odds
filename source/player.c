#include "player.h"

void player_init(Player *p) {
    p->x = 0.0f;
    p->z = 0.0f;
    p->speed = 0.08f;
}

void player_update(Player *p) {
    circlePosition pos;
    hidCircleRead(&pos);

    p->x += (pos.dx / 156.0f) * p->speed;
    p->z -= (pos.dy / 156.0f) * p->speed;
}
