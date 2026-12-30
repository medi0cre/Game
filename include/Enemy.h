#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    EnemyStateIdle = 0,
    EnemyStatePatrol = 1,
    EnemyStateChase = 2,
    EnemyStateAttack = 3,
    EnemyStateJump = 4,
    EnemyStateDead = 5
} EnemyState;

typedef enum {
    YellowNinja = 0,
} EnemyType;

typedef struct {
    EnemyType Type;
    EnemyState State;
    float Speed;
    float AggroRange;
} AI;

void YellowNinjaAI(uint16_t ID);
void YellowNinjaAnimation(uint16_t ID);
