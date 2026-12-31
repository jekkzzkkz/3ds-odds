#ifndef PLAYER_H
#define PLAYER_H

#include <3ds.h>

typedef struct {
    float x;
    float z;
    float speed;
} Player;

void player_init(Player *p);
void player_update(Player *p);

#endif
