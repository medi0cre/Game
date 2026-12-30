#include <System.h>
#include <Assets.h>
#include <Utils.h>
#include <Component.h>
#include <math.h>

void S_AI(uint16_t LastEnemy)
{
    World* W = &CurrentGame.GameWorld;
    Enforce(LastEnemy <= MaxEntityCount,
        "Invalid arguments inside S_AI()");

    for (uint16_t i = 0; i < LastEnemy; i++)
    {
        uint16_t ID = W->TempEnemyArray[i];
        Enforce(ID < MaxEntityCount,
            "Invalid enemy ID inside S_AI()");

        switch (W->AIs[ID].Type)
        {
        case YellowNinja: { YellowNinjaAI(ID); break; }
        default:
        {
            Enforce(false, "Unknown enemy type detected. Fatal error");
            break;
        }
        }
    }
}

void S_Gravity(uint16_t LastGravity)
{
    Enforce(LastGravity < MaxEntityCount,
        "Precondition broken inside S_Gravity()");

    World* W = &CurrentGame.GameWorld;

    for (uint16_t i = 0; i < LastGravity; i++)
    {
        uint16_t ID = W->TempGravityArray[i];
        float* MagnitudeY = &W->Movements[ID].Magnitude.y;
        float* DirectionY = &W->Movements[ID].Direction.y;

        Enforce(ID < MaxEntityCount
            && W->Gravities[ID].Acceleration > 0.0f
            && *MagnitudeY <= W->Gravities[ID].MaxVelocity
            && *MagnitudeY >= 0.0f
            && (*DirectionY == 1.0f || *DirectionY == -1.0f)
            , "Invalid values inside S_Gravity()");

        float Velocity = (*MagnitudeY) * (*DirectionY);
        Velocity += W->Gravities[ID].Acceleration;

        Velocity = fminf(Velocity, W->Gravities[ID].MaxVelocity);
        *MagnitudeY = fabsf(Velocity);
        *DirectionY = Velocity >= 0.0f ? 1.0f : -1.0f;
    }
}

void S_Animation(uint16_t LastEnemy)
{
    World* W = &CurrentGame.GameWorld;
    Enforce(LastEnemy < MaxEntityCount, "Invalid enemy in S_Animation");

    for (uint16_t i = 0; i < LastEnemy; i++)
    {
        uint16_t ID = W->TempEnemyArray[i];
        Enforce(LastEnemy < MaxEntityCount, "Invalid enemy in S_Animation");

        switch (W->AIs[ID].Type)
        {
        case YellowNinja: { YellowNinjaAnimation(ID); break; }
        default:
        {
            Enforce(false, "Unknown enemy animation");
            break;
        }
        }
    }

    uint16_t PID = CurrentGame.GamePlayer.ID;
    uint16_t Character = CurrentGame.GamePlayer.Character;

    Enforce(W->TempAnimationArray
        && W->LastAnimation < MaxEntityCount
        , "Precondition broken inside S_Animation()");

    switch (CurrentGame.GamePlayer.State)
    {
    case PlayerStateIdle:
    {
        switch (Character)
        {
        case Samurai: { W->Animations[PID].ID = SamuraiIdle; break; }
        case Hunter: { W->Animations[PID].ID = HunterIdle; break; }
        case Fighter: { W->Animations[PID].ID = FighterIdle; break; }
        default: { Enforce(false, "Invalid character in animation system"); return; }
        }

        break;
    }
    case PlayerStateRunning:
    {
        switch (Character)
        {
        case Samurai: { W->Animations[PID].ID = SamuraiRun; break; }
        case Hunter: { W->Animations[PID].ID = HunterRun; break; }
        case Fighter: { W->Animations[PID].ID = FighterRun; break; }
        default: { Enforce(false, "Invalid character in animation system"); return; }
        }

        break;
    }
    case PlayerStateJumping:
    {
        switch (Character)
        {
        case Samurai: { W->Animations[PID].ID = SamuraiJump; break; }
        case Hunter: { W->Animations[PID].ID = HunterJump; break; }
        case Fighter: { W->Animations[PID].ID = FighterJump; break; }
        default: { Enforce(false, "Invalid character in animation system"); return; }
        }

        break;
    }
    case PlayerStateAttacking:
    {
        switch (Character)
        {
        case Samurai: { W->Animations[PID].ID = SamuraiAttack1; break; }
        case Hunter: { W->Animations[PID].ID = HunterAttack1; break; }
        case Fighter: { W->Animations[PID].ID = FighterAttack1; break; }
        default: { Enforce(false, "Invalid character in animation system"); return; }
        }

        break;
    }
    case PlayerStateParrying:
    {
        switch (Character)
        {
        case Samurai: { W->Animations[PID].ID = SamuraiShield; break; }
        case Hunter: { W->Animations[PID].ID = HunterShield; break; }
        case Fighter: { W->Animations[PID].ID = FighterShield; break; }
        default: { Enforce(false, "Invalid character in animation system"); return; }
        }

        break;
    }
    default:
    {
        Enforce(false, "Impossible player state encountered");
        return;
    }
    }

    for (uint16_t i = 0; i < W->LastAnimation; i++)
    {
        uint16_t ID = W->TempAnimationArray[i];
        Enforce(ID < MaxEntityCount, "Invalid ID inside S_Animation()");
        Animation* A = &CurrentGame.GameWorld.Animations[ID];

        if (A->FramesPassed >= CurrentGame.AnimationMDArray[A->ID].FrameDuration)
        {
            uint16_t* Frame = &A->CurrentFrame;
            *Frame = (*Frame + 1) % CurrentGame.AnimationMDArray[A->ID].FrameCount;
            A->FramesPassed = 0;
        }

        A->FramesPassed++;
    }
}

void S_MovementX(uint16_t LastEnemy)
{
    World* W = &CurrentGame.GameWorld;
    Enforce(LastEnemy < MaxEntityCount, "Invalid enemy in S_MovementX");

    for (uint16_t i = 0; i < LastEnemy; i++)
    {
        uint16_t ID = W->TempEnemyArray[i];
        Enforce(ID < MaxEntityCount, "Invalid enemy in S_MovementX");

        float MagnitudeX = W->Movements[ID].Magnitude.x;
        float DirectionX = W->Movements[ID].Direction.x;

        W->Movements[ID].PreviousPosition.x = W->Spatials[ID].Position.x;
        W->Spatials[ID].Position.x += MagnitudeX * DirectionX;
    }

    uint16_t* State = &CurrentGame.GamePlayer.State;
    if (*State == PlayerStateAttacking || *State == PlayerStateParrying) { return; }

    uint16_t PID = CurrentGame.GamePlayer.ID;
    Input UserInput = CurrentGame.GamePlayer.UserInput;


    Enforce(PID < MaxEntityCount, "Invalid Player ID");

    float* MagnitudeX = &W->Movements[PID].Magnitude.x;
    float* DirectionX = &W->Movements[PID].Direction.x;

    if (UserInput.Right && !UserInput.Left)
    {
        *MagnitudeX = CurrentGame.GamePlayer.Speed;
        *DirectionX = 1.0f;

        if (*State != PlayerStateJumping) { *State = PlayerStateRunning; }
    }
    else if (!UserInput.Right && UserInput.Left)
    {
        *MagnitudeX = CurrentGame.GamePlayer.Speed;
        *DirectionX = -1.0f;

        if (*State != PlayerStateJumping) { *State = PlayerStateRunning; }
    }
    else
    {
        *MagnitudeX = 0.0f;
        if (*State != PlayerStateJumping) { *State = PlayerStateIdle; }
    }

    W->Movements[PID].PreviousPosition.x = W->Spatials[PID].Position.x;
    W->Spatials[PID].Position.x += (*MagnitudeX) * (*DirectionX);
}

void S_CollisionX(uint16_t LastTile, uint16_t LastEnemy)
{
    Enforce(LastEnemy < MaxEntityCount
        && LastTile < MaxEntityCount,
        "S_CollisionX: Invalid entity ID");

    World* W = &CurrentGame.GameWorld;

    for (uint16_t i = 0; i < LastEnemy; i++)
    {
        for (uint16_t j = 0; j < LastTile; j++)
        {
            uint16_t EID = W->TempEnemyArray[i];
            uint16_t TID = W->TempTileArray[j];
            Enforce(EID < MaxEntityCount && TID < MaxEntityCount,
                "Invalid enemy in S_CollisionX");

            Rectangle EnemyBox = {
                .x = W->Spatials[EID].Position.x,
                .y = W->Spatials[EID].Position.y,
                .width = W->CollisionBoxes[EID].Width,
                .height = W->CollisionBoxes[EID].Height
            };

            Rectangle TileBox = {
                .x = W->Spatials[TID].Position.x,
                .y = W->Spatials[TID].Position.y,
                .width = W->CollisionBoxes[TID].Width,
                .height = W->CollisionBoxes[TID].Height
            };

            Rectangle Overlap = GetCollisionRec(EnemyBox, TileBox);
            if (Overlap.width == 0.0f || Overlap.height == 0.0f) { continue; }

            float* PositionX = &W->Spatials[EID].Position.x;
            float* PPositionX = &W->Movements[EID].PreviousPosition.x;

            // Enemy hits tile from the right
            if (*PositionX < W->Movements[EID].PreviousPosition.x)
            {
                *PositionX += Overlap.width;
                *PPositionX = *PositionX;
                W->Movements[EID].Magnitude.x = 0.0f;
            }

            // Enemy hits tile from the left
            else if (*PositionX > W->Movements[EID].PreviousPosition.x)
            {
                *PositionX -= Overlap.width;
                *PPositionX = *PositionX;
                W->Movements[EID].Magnitude.x = 0.0f;
            }
        }
    }

    uint16_t* State = &CurrentGame.GamePlayer.State;
    if (*State == PlayerStateAttacking || *State == PlayerStateParrying) { return; }

    uint16_t PID = CurrentGame.GamePlayer.ID;
    float* PositionX = &W->Spatials[PID].Position.x;
    float* PPositionX = &W->Movements[PID].PreviousPosition.x;

    // Player tile collisions
    for (uint16_t i = 0; i < LastTile; i++)
    {
        uint16_t ID = W->TempTileArray[i];
        Enforce(ID < MaxEntityCount, "Invalid ID inside S_Collision()");

        Rectangle PlayerBox = {
            .x = W->Spatials[PID].Position.x,
            .y = W->Spatials[PID].Position.y,
            .width = W->CollisionBoxes[PID].Width,
            .height = W->CollisionBoxes[PID].Height
        };

        Rectangle TileBox = {
            .x = W->Spatials[ID].Position.x,
            .y = W->Spatials[ID].Position.y,
            .width = W->CollisionBoxes[ID].Width,
            .height = W->CollisionBoxes[ID].Height
        };

        Rectangle Overlap = GetCollisionRec(PlayerBox, TileBox);
        if (Overlap.width == 0.0f || Overlap.height == 0.0f) { continue; }

        // Player hits tile from the right
        if (*PositionX < W->Movements[PID].PreviousPosition.x)
        {
            *PositionX += Overlap.width;
            *PPositionX = *PositionX;
            W->Movements[PID].Magnitude.x = 0.0f;
        }

        // Player hits tile from the left
        else if (*PositionX > W->Movements[PID].PreviousPosition.x)
        {
            *PositionX -= Overlap.width;
            *PPositionX = *PositionX;
            W->Movements[PID].Magnitude.x = 0.0f;
        }
    }

    // Player enemy collisions
    for (uint16_t i = 0; i < LastEnemy; i++)
    {
        uint16_t ID = W->TempEnemyArray[i];
        Enforce(ID < MaxEntityCount, "Invalid ID inside S_Collision()");

        Rectangle PlayerBox = {
            .x = W->Spatials[PID].Position.x,
            .y = W->Spatials[PID].Position.y,
            .width = W->CollisionBoxes[PID].Width,
            .height = W->CollisionBoxes[PID].Height
        };

        Rectangle EnemyBox = {
            .x = W->Spatials[ID].Position.x,
            .y = W->Spatials[ID].Position.y,
            .width = W->CollisionBoxes[ID].Width,
            .height = W->CollisionBoxes[ID].Height
        };

        Rectangle Overlap = GetCollisionRec(PlayerBox, EnemyBox);
        if (Overlap.width == 0.0f || Overlap.height == 0.0f) { continue; }

        Enforce(false,
            "Enemy collision is 100x more complicated\n"
            "than people think so this is unimplemented for now\n");
    }
}

void S_MovementY(uint16_t LastEnemy)
{
    uint16_t PID = CurrentGame.GamePlayer.ID;
    World* W = &CurrentGame.GameWorld;

    for (uint16_t i = 0; i < LastEnemy; i++)
    {
        uint16_t ID = W->TempEnemyArray[i];
        Enforce(ID < MaxEntityCount,
            "Invalid enemy ID in MovementY");

        float* MagnitudeY = &W->Movements[ID].Magnitude.y;
        float* DirectionY = &W->Movements[ID].Direction.y;

        W->Movements[ID].PreviousPosition.y = W->Spatials[ID].Position.y;
        W->Spatials[ID].Position.y += (*MagnitudeY) * (*DirectionY);
    }

    float* MagnitudeY = &W->Movements[PID].Magnitude.y;
    float* DirectionY = &W->Movements[PID].Direction.y;

    Input UserInput = CurrentGame.GamePlayer.UserInput;
    uint16_t* State = &CurrentGame.GamePlayer.State;

    // Player jumps
    if (UserInput.Up
        && W->Jumps[PID].CanJump
        && (*State == PlayerStateIdle || *State == PlayerStateRunning))
    {
        float Velocity = -W->Jumps[PID].InitialVelocity;
        Velocity = fmaxf(Velocity, -W->Gravities[PID].MaxVelocity);

        *MagnitudeY = fabsf(Velocity);
        *DirectionY = Velocity >= 0.0f ? 1.0f : -1.0f;

        W->Jumps[PID].CanJump = false;
        *State = PlayerStateJumping;
    }

    // Player lets go of jump halfway
    if (!UserInput.Up && *State == PlayerStateJumping
        && *MagnitudeY > 0.0f && *DirectionY == -1.0f)
    {
        *MagnitudeY = 0.0f;
        *DirectionY = 1.0f;
    }

    // Used to prevent bunny hops
    if (*State != PlayerStateJumping && !UserInput.Up) { W->Jumps[PID].CanJump = true; }

    W->Movements[PID].PreviousPosition.y = W->Spatials[PID].Position.y;
    W->Spatials[PID].Position.y += (*MagnitudeY) * (*DirectionY);
}

void S_CollisionY(uint16_t LastTile, uint16_t LastEnemy)
{
    Enforce(LastEnemy < MaxEntityCount
        && LastTile < MaxEntityCount,
        "S_CollisionY: Invalid entity ID");

    uint16_t PID = CurrentGame.GamePlayer.ID;
    World* W = &CurrentGame.GameWorld;

    // Ironically, the order is VERY important here
    // Enemy movement updates must be resolved before player
    // Otherwise, the enemies can get pushed into the player causing weird bugs

    // Enemy tile collisions
    for (uint16_t i = 0; i < LastEnemy; i++)
    {
        uint16_t EID = W->TempEnemyArray[i];
        Enforce(EID < MaxEntityCount,
            "Invalid enemy ID");

        for (uint16_t j = 0; j < LastTile; j++)
        {
            uint16_t TID = W->TempTileArray[j];
            Enforce(TID < MaxEntityCount,
                "Invalid tile ID");

            Rectangle TileBox = {
                .x = W->Spatials[TID].Position.x,
                .y = W->Spatials[TID].Position.y,
                .width = W->CollisionBoxes[TID].Width,
                .height = W->CollisionBoxes[TID].Height
            };

            Rectangle EnemyBox = {
                .x = W->Spatials[EID].Position.x,
                .y = W->Spatials[EID].Position.y,
                .width = W->CollisionBoxes[EID].Width,
                .height = W->CollisionBoxes[EID].Height
            };

            Rectangle Overlap = GetCollisionRec(TileBox, EnemyBox);
            if (Overlap.width == 0.0f || Overlap.height == 0.0f) { continue; }

            float* PositionY = &W->Spatials[EID].Position.y;
            float* PPositionY = &W->Movements[EID].PreviousPosition.y;

            // Enemy hits tile from below
            if (*PositionY < W->Movements[EID].PreviousPosition.y)
            {
                *PositionY += Overlap.height;
                *PPositionY = *PositionY;

                W->Movements[EID].Magnitude.y = 0.0f;
                W->Movements[EID].Direction.y = 1.0f;
            }

            // Enemy hits tile from above
            else if (*PositionY > W->Movements[EID].PreviousPosition.y)
            {
                *PositionY -= Overlap.height;
                *PPositionY = *PositionY;

                W->Movements[EID].Magnitude.y = 0.0f;
                W->Movements[EID].Direction.y = 1.0f;
            }
        }
    }

    float* PositionY = &W->Spatials[PID].Position.y;
    float* PPositionY = &W->Movements[PID].PreviousPosition.y;
    bool PlayerStand = false;

    // Player tile collisions
    for (uint16_t i = 0; i < LastTile; i++)
    {
        uint16_t ID = W->TempTileArray[i];
        Enforce(ID < MaxEntityCount, "Invalid ID inside S_CollisionY");

        Rectangle PlayerBox = {
            .x = W->Spatials[PID].Position.x,
            .y = W->Spatials[PID].Position.y,
            .width = W->CollisionBoxes[PID].Width,
            .height = W->CollisionBoxes[PID].Height
        };

        Rectangle TileBox = {
            .x = W->Spatials[ID].Position.x,
            .y = W->Spatials[ID].Position.y,
            .width = W->CollisionBoxes[ID].Width,
            .height = W->CollisionBoxes[ID].Height
        };

        Rectangle Overlap = GetCollisionRec(PlayerBox, TileBox);
        if (Overlap.width == 0.0f || Overlap.height == 0.0f) { continue; }

        // Player hits tile from below
        if (*PositionY < W->Movements[PID].PreviousPosition.y)
        {
            *PositionY += Overlap.height;
            *PPositionY = *PositionY;

            W->Movements[PID].Magnitude.y = 0.0f;
            W->Movements[PID].Direction.y = 1.0f;
        }

        // Player hits tile from above
        else if (*PositionY > W->Movements[PID].PreviousPosition.y)
        {
            *PositionY -= Overlap.height;
            *PPositionY = *PositionY;

            W->Movements[PID].Magnitude.y = 0.0f;
            W->Movements[PID].Direction.y = 1.0f;
            PlayerStand = true;
        }
    }

    // Player enemy collisions
    for (uint16_t i = 0; i < LastEnemy; i++)
    {
        uint16_t ID = W->TempEnemyArray[i];
        Enforce(ID < MaxEntityCount, "Invalid ID inside S_Collision()");

        Rectangle PlayerBox = {
            .x = W->Spatials[PID].Position.x,
            .y = W->Spatials[PID].Position.y,
            .width = W->CollisionBoxes[PID].Width,
            .height = W->CollisionBoxes[PID].Height
        };

        Rectangle EnemyBox = {
            .x = W->Spatials[ID].Position.x,
            .y = W->Spatials[ID].Position.y,
            .width = W->CollisionBoxes[ID].Width,
            .height = W->CollisionBoxes[ID].Height
        };

        Rectangle Overlap = GetCollisionRec(PlayerBox, EnemyBox);
        if (Overlap.width == 0.0f || Overlap.height == 0.0f) { continue; }

        // Player hits enemy from below
        if (*PositionY < W->Movements[PID].PreviousPosition.y)
        {
            *PositionY += Overlap.height;
            *PPositionY = *PositionY;

            W->Movements[PID].Magnitude.y = 0.0f;
            W->Movements[PID].Direction.y = 1.0f;
        }

        // Player hits enemy from above
        else if (*PositionY > W->Movements[PID].PreviousPosition.y)
        {
            *PositionY -= Overlap.height;
            *PPositionY = *PositionY;

            W->Movements[PID].Magnitude.y = 0.0f;
            W->Movements[PID].Direction.y = 1.0f;
            PlayerStand = true;
        }
    }

    uint16_t* State = &CurrentGame.GamePlayer.State;
    Input UserInput = CurrentGame.GamePlayer.UserInput;

    if (!PlayerStand) { *State = PlayerStateJumping; }
    else if (*State == PlayerStateAttacking || *State == PlayerStateParrying) { return; }
    else if (UserInput.Left != UserInput.Right) { *State = PlayerStateRunning; }
    else { *State = PlayerStateIdle; }
}

void S_Parry(void)
{
    Input UserInput = CurrentGame.GamePlayer.UserInput;
    uint16_t PID = CurrentGame.GamePlayer.ID;
    uint16_t* State = &CurrentGame.GamePlayer.State;

    World* W = &CurrentGame.GameWorld;
    uint16_t AnimationID = W->Animations[PID].ID;
    AnimationMetadata MD = CurrentGame.AnimationMDArray[AnimationID];

    // Hacky but gets the job done for now
    if (*State == PlayerStateParrying
        && W->Animations[PID].CurrentFrame + 1 >= MD.FrameCount
        && W->Animations[PID].FramesPassed >= MD.FrameDuration)
    {
        if (UserInput.Left != UserInput.Right) { *State = PlayerStateRunning; }
        else { *State = PlayerStateIdle; }
    }

    if (UserInput.X
        && *State != PlayerStateParrying
        && *State != PlayerStateJumping)
    {
        *State = PlayerStateParrying;
    }
}

void S_Attack(void)
{
    Input UserInput = CurrentGame.GamePlayer.UserInput;
    uint16_t PID = CurrentGame.GamePlayer.ID;
    uint16_t* State = &CurrentGame.GamePlayer.State;

    World* W = &CurrentGame.GameWorld;
    uint16_t AnimationID = W->Animations[PID].ID;
    AnimationMetadata MD = CurrentGame.AnimationMDArray[AnimationID];

    // Hacky but gets the job done for now
    if (*State == PlayerStateAttacking
        && W->Animations[PID].CurrentFrame + 1 >= MD.FrameCount
        && W->Animations[PID].FramesPassed >= MD.FrameDuration)
    {
        if (UserInput.Left != UserInput.Right) { *State = PlayerStateRunning; }
        else { *State = PlayerStateIdle; }
    }

    if (UserInput.Z
        && *State != PlayerStateAttacking
        && *State != PlayerStateJumping)
    {
        *State = PlayerStateAttacking;
    }
}

void S_Camera(void)
{
    World* W = &CurrentGame.GameWorld;
    uint16_t PID = CurrentGame.GamePlayer.ID;

    Enforce(PID < MaxEntityCount,
        "Invalid Player ID inside S_Camera()");

    Camera2D* Camera = &CurrentGame.GameCamera;
    Camera->offset = (Vector2) {
        GetRenderWidth() * 0.5f,
        GetRenderHeight() * 0.5f
    };

    float PlayerX = W->Spatials[PID].Position.x + W->CollisionBoxes[PID].Width * 0.5f;
    float PlayerY = W->Spatials[PID].Position.y + W->CollisionBoxes[PID].Height * 0.5f;

    float Left = Camera->target.x - CameraBoxWidth * 0.5f;
    float Right = Camera->target.x + CameraBoxWidth * 0.5f;
    float Top = Camera->target.y - CameraBoxHeight * 0.5f;
    float Bottom = Camera->target.y + CameraBoxHeight * 0.5f;

    if (PlayerX < Left) { Camera->target.x = PlayerX + CameraBoxWidth * 0.5f; }
    if (PlayerX > Right) { Camera->target.x = PlayerX - CameraBoxWidth * 0.5f; }
    if (PlayerY < Top) { Camera->target.y = PlayerY + CameraBoxHeight * 0.5f; }
    if (PlayerY > Bottom) { Camera->target.y = PlayerY - CameraBoxHeight * 0.5f; }
}

