#pragma once
#include <Game.h>

void S_MovementX(uint16_t LastEnemy);
void S_CollisionX(uint16_t LastTile, uint16_t LastEnemy);
void S_MovementY(uint16_t LastEnemy);
void S_CollisionY(uint16_t LastTile, uint16_t LastEnemy);
void S_Camera(void);
void S_Animation(uint16_t LastEnemy);
void S_Gravity(uint16_t LastGravity);
void S_Attack(void);
void S_Parry(void);
void S_AI(uint16_t LastEnemy);
