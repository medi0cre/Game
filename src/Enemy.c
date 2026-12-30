#include <Enemy.h>
#include <Game.h>
#include <Utils.h>
#include <raymath.h>

void YellowNinjaAI(uint16_t ID)
{
    World* W = &CurrentGame.GameWorld;
    uint16_t PID = CurrentGame.GamePlayer.ID;

    AI* EnemyAI = &W->AIs[ID];
    Spatial* S = &W->Spatials[ID];
    Movement* M = &W->Movements[ID];

    Vector2 EnemyCenter = {
        .x = S->Position.x + W->CollisionBoxes[ID].Width * 0.5f,
        .y = S->Position.y + W->CollisionBoxes[ID].Height * 0.5f
    };

    Vector2 PlayerCenter = {
        .x = W->Spatials[PID].Position.x + W->CollisionBoxes[PID].Width * 0.5f,
        .y = W->Spatials[PID].Position.y + W->CollisionBoxes[PID].Height * 0.5f
    };

    float Distance = Vector2Distance(EnemyCenter, PlayerCenter);
    bool PlayerInRange = Distance < EnemyAI->AggroRange ? true : false;

    switch (EnemyAI->State)
    {
    case EnemyStateIdle:
    {
        M->Magnitude.x = 0.0f;
        if (PlayerInRange) { EnemyAI->State = EnemyStateChase; }
        break;
    }

    case EnemyStateChase:
    {
        M->Magnitude.x = EnemyAI->Speed;
        M->Direction.x = EnemyCenter.x < PlayerCenter.x ? 1.0f : -1.0f;
        if (!PlayerInRange) { EnemyAI->State = EnemyStateIdle; }
        break;
    }

    case EnemyStateDead:
    {
        DestroyEntity(ID);
        break;
    }

    default:
    {
        Enforce(false, "Invalid enemy AI state");
        break;
    }
    }
}

void YellowNinjaAnimation(uint16_t ID)
{
    World* W = &CurrentGame.GameWorld;
    Enforce(W->AIs[ID].Type == YellowNinja, "Wrong enemy detected, fatal error");

    switch (W->AIs[ID].State)
    {
    case EnemyStateIdle: { W->Animations[ID].ID = YellowNinjaIdle; break; }
    case EnemyStateChase: { W->Animations[ID].ID = YellowNinjaWalk; break; }
    default:
    {
        Enforce(false, "Impossible enemy state encountered");
        return;
    }
    }
}
