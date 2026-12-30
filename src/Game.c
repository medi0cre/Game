#include <Game.h>
#include <Assets.h>
#include <Component.h>
#include <Utils.h>
#include <Entity.h>
#include <System.h>
#include <raylib.h>

Game CurrentGame = { 0 };

void GameUpdate(void)
{
    World* W = &CurrentGame.GameWorld;

    uint16_t LastGravity = 0;
    uint16_t LastTile = 0;
    uint16_t LastEnemy = 0;

    // Declare these in the World struct since they are needed for rendering
    W->LastAnimation = 0;
    W->LastTexture = 0;

    for (uint16_t i = 0; i < MaxEntityCount; i++)
    {
        if (!W->Actives[i]) { continue; }
        uint64_t Component = W->Components[i];
        Enforce(Component != 0, "Useless entity");

        if (Component & CGravity) { W->TempGravityArray[LastGravity++] = i; }
        if (Component & CAnimation) { W->TempAnimationArray[W->LastAnimation++] = i; }
        if (Component & CTexture) { W->TempTextureArray[W->LastTexture++] = i; }

        if (Component == CTile) { W->TempTileArray[LastTile++] = i; }
        if (Component == CEnemy) { W->TempEnemyArray[LastEnemy++] = i; }
    }

    uint16_t PreviousState = CurrentGame.GamePlayer.State;
    uint16_t* State = &CurrentGame.GamePlayer.State;

    if (CurrentGame.GamePlayer.UserInput.C
        && (*State == PlayerStateIdle
        || *State == PlayerStateRunning))
    {
        SwitchCharacter();
    }

    S_AI(LastEnemy);
    S_Gravity(LastGravity);
    S_MovementX(LastEnemy);
    S_CollisionX(LastTile, LastEnemy);
    S_MovementY(LastEnemy);
    S_CollisionY(LastTile, LastEnemy);
    S_Attack();
    S_Parry();
    S_Camera();

    if (*State != PreviousState)
    {
        uint16_t PID = CurrentGame.GamePlayer.ID;
        W->Animations[PID].CurrentFrame = 0;
        W->Animations[PID].FramesPassed = 0;
    }

    S_Animation(LastEnemy);

    CurrentGame.GameFrame++;
}

void GameRender(void)
{
    World* W = &CurrentGame.GameWorld;

    BeginDrawing();
    ClearBackground(BLACK);
    BeginMode2D(CurrentGame.GameCamera);

    for (uint16_t i = 0; i < W->LastTexture; i++)
    {
        uint16_t ID = W->TempTextureArray[i];
        Enforce(ID < MaxEntityCount
            && W->Textures[ID] < TextureCount, "Invalid texture");

        DrawTextureEx(CurrentGame.TextureArray[W->Textures[ID]],
            W->Spatials[ID].Position, 0.0f, W->Spatials[ID].Scale, WHITE);

        // Debug Lines
        if (W->Components[ID] & CCollisionBox)
        {
            Rectangle TextureRectangle = {
                .x = W->Spatials[ID].Position.x,
                .y = W->Spatials[ID].Position.y,
                .width = W->CollisionBoxes[ID].Width,
                .height = W->CollisionBoxes[ID].Height
            };

            DrawRectangleLinesEx(TextureRectangle, 1.0f, RED);
        }
    }

    for (uint16_t i = 0; i < W->LastAnimation; i++)
    {
        uint16_t ID = W->TempAnimationArray[i];
        Enforce(ID < MaxEntityCount, "Invalid animation");

        // Assume that all animation frames are square
        Animation A = W->Animations[ID];
        AnimationMetadata MD = CurrentGame.AnimationMDArray[A.ID];

        uint16_t FrameWidth = MD.SpriteSheet.height;
        Rectangle AlphaBorder = MD.DrawRegion[A.CurrentFrame];

        Rectangle Source = {
            .x = FrameWidth * A.CurrentFrame + AlphaBorder.x,
            .y = AlphaBorder.y,
            .width = W->Movements[ID].Direction.x * AlphaBorder.width,
            .height = AlphaBorder.height
        };

        float Scale = W->Spatials[ID].Scale;
        CollisionBox Box = W->CollisionBoxes[ID];

        Vector2 Offset = {
            .x = (Box.Width - AlphaBorder.width * Scale) / 2.0f,
            .y = Box.Height - AlphaBorder.height * Scale
        };

        Rectangle Destination = {
            .x = W->Spatials[ID].Position.x + Offset.x,
            .y = W->Spatials[ID].Position.y + Offset.y,
            .width = Source.width * W->Spatials[ID].Scale,
            .height = Source.height * W->Spatials[ID].Scale
        };

        DrawTexturePro(MD.SpriteSheet, Source, Destination, (Vector2) { 0.0f, 0.0f }, 0.0f, WHITE);

        // Debug Lines
        if (W->Components[ID] & CCollisionBox)
        {
            Rectangle AnimationRectangle = {
                .x = W->Spatials[ID].Position.x,
                .y = W->Spatials[ID].Position.y,
                .width = W->CollisionBoxes[ID].Width,
                .height = W->CollisionBoxes[ID].Height
            };

            DrawRectangleLinesEx(AnimationRectangle, 1.0f, RED);
        }
    }

    EndMode2D();

    // Draw UI
    uint16_t PID = CurrentGame.GamePlayer.ID;
    float Current = (float)W->Healths[PID].Current;
    float Max = (float)W->Healths[PID].Max;

    Rectangle HealthBar = {
        .x = 45.0f,
        .y = 19.0f,
        .width = (400.0f * Current) / Max,
        .height = 10.0f
    };

    Rectangle HealthBarOutline = {
        .x = 45.0f,
        .y = 19.0f,
        .width = 400.0f,
        .height = 10.0f
    };

    DrawText("HP", 14.0f, 16.0f, 18, GREEN);
    DrawRectangleRounded(HealthBar, 0.5f, 4, GREEN);
    DrawRectangleRoundedLines(HealthBarOutline, 0.5f, 4, WHITE);

    EndDrawing();
}

void LoadLevel(const char* File)
{
    FILE* Level = fopen(File, "rb");
    Enforce(Level, "Failed to load level for the game");

    ArenaSnapshot(&CurrentGame.GameArena);
    char* Line = ArenaAlloc(&CurrentGame.GameArena, MaxLineSize, _Alignof(char));
    Enforce(Line, "Failed to allocate line buffer");

    PlayerInit();
    World* W = &CurrentGame.GameWorld;

    // Read from file and load other entities
    while (fgets(Line, MaxLineSize, Level) != NULL)
    {
        // Skip whitespaces, ignore comments and read until null terminator
        while (*Line == ' ' || *Line == '\n'
            || *Line == '\t' || *Line == '\r') { Line++; }

        if (*Line == '#' || *Line == '\0') { continue; }

        int Type = 0;
        if (sscanf(Line, "%d", &Type) != 1)
        {
            TraceLog(LOG_WARNING, "Failed to load line properly");
            continue;
        }

        switch (Type)
        {
            case Decoration:
            {
                int TextureID, PositionX, PositionY;
                int ScaleNumerator, ScaleDenominator;

                if (sscanf(Line, "%d, %d, %d, %d, %d, %d",
                    &Type,
                    &TextureID,
                    &PositionX,
                    &PositionY,
                    &ScaleNumerator,
                    &ScaleDenominator) != 6)
                {
                    TraceLog(LOG_WARNING, "Failed to load decoration");
                    continue;
                }

                uint16_t Dec = CreateEntity();
                Enforce(Dec < MaxEntityCount, "Failed to create entity");

                W->Components[Dec] = CDecoration;

                W->Spatials[Dec] = (Spatial) {
                    .Position = { (float)PositionX, (float)PositionY },
                    .Scale = (float)ScaleNumerator / (float)ScaleDenominator
                };

                W->Textures[Dec] = (uint16_t)TextureID;

                break;
            }
            case Tile:
            {
                int TextureID, PositionX, PositionY;
                int ScaleNumerator, ScaleDenominator;
                int CollisionBoxX, CollisionBoxY;

                if (sscanf(Line, "%d, %d, %d, %d, %d, %d, %d, %d",
                    &Type,
                    &TextureID,
                    &PositionX,
                    &PositionY,
                    &ScaleNumerator,
                    &ScaleDenominator,
                    &CollisionBoxX,
                    &CollisionBoxY) != 8)
                {
                    TraceLog(LOG_WARNING, "Failed to load tile properly");
                    continue;
                }

                uint16_t Tile = CreateEntity();
                Enforce(Tile < MaxEntityCount, "Failed to create entity");

                W->Components[Tile] = CTile;

                W->Spatials[Tile] = (Spatial) {
                    .Position = { (float)PositionX, (float)PositionY },
                    .Scale = (float)ScaleNumerator / (float)ScaleDenominator
                };

                W->CollisionBoxes[Tile] = (CollisionBox) {
                    .Width = CollisionBoxX,
                    .Height = CollisionBoxY
                };

                W->Textures[Tile] = (uint16_t)TextureID;

                break;
            }
            case Enemy:
            {
                int AnimationID, PositionX, PositionY;
                int ScaleNumerator, ScaleDenominator;
                int CollisionBoxX, CollisionBoxY;

                if (sscanf(Line, "%d, %d, %d, %d, %d, %d, %d, %d",
                    &Type,
                    &AnimationID,
                    &PositionX,
                    &PositionY,
                    &ScaleNumerator,
                    &ScaleDenominator,
                    &CollisionBoxX,
                    &CollisionBoxY) != 8)
                {
                    TraceLog(LOG_WARNING, "Failed to load enemy properly");
                    continue;
                }

                uint16_t Enemy = CreateEntity();
                Enforce(Enemy < MaxEntityCount, "Failed to create entity");

                W->Components[Enemy] = CEnemy;

                float Scale = (float)ScaleNumerator / (float)ScaleDenominator;

                W->Spatials[Enemy] = (Spatial) {
                    .Scale = Scale,
                    .Position = { (float)PositionX, (float)PositionY }
                };

                W->Movements[Enemy] = (Movement) {
                    .Magnitude = { 0.0f, 0.0f },
                    .Direction = { 1.0f, 1.0f },
                    .PreviousPosition = W->Spatials[Enemy].Position
                };

                // Take the first animation frame size as the hitbox size
                AnimationMetadata MD = CurrentGame.AnimationMDArray[AnimationID];
                Rectangle FirstFrame = MD.DrawRegion[0];

                W->CollisionBoxes[Enemy] = (CollisionBox) {
                    .Width = FirstFrame.width * Scale,
                    .Height = FirstFrame.height * Scale
                };

                W->Animations[Enemy] = (Animation) {
                    .ID = AnimationID,
                    .CurrentFrame = 0,
                    .FramesPassed = 0,
                };

                W->Gravities[Enemy] = (Gravity) {
                    .Acceleration = 0.5f,
                    .MaxVelocity = 20.0f
                };

                W->Healths[Enemy] = (Health) {
                    .Max = 10000,
                    .Current = 10000
                };

                W->Jumps[Enemy] = (Jump) {
                    .InitialVelocity = 16,
                    .CanJump = true
                };

                W->AIs[Enemy] = (AI) {
                    .Type = YellowNinja,
                    .State = EnemyStateIdle,
                    .Speed = 3.0f,
                    .AggroRange = 300
                };

                break;
            }
            default:
            {
                Enforce(false, "Unknown entity type encountered");
                return;
            }
        }
    }

    ArenaResetToSnapshot(&CurrentGame.GameArena);
    fclose(Level);
}

void GameInit(void)
{
    CurrentGame.GameFrame = 0;
    World* W = &CurrentGame.GameWorld;

    Enforce(ArenaInit(&CurrentGame.GameArena, ArenaSize),
        "Failed to initialize arena");

    LoadAssets();

    CurrentGame.GameCamera = (Camera2D) {
        .target = { GetRenderWidth() * 0.5f, GetRenderHeight() * 0.5f },
        .rotation = 0.0f,
        .zoom = 1.0f,
        .offset = { GetRenderWidth() * 0.5f, GetRenderHeight() * 0.5f }
    };

    W->Components = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(uint64_t), _Alignof(uint64_t));
    W->Actives = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(bool), _Alignof(bool));
    W->Spatials = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(Spatial), _Alignof(Spatial));
    W->Movements = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(Movement), _Alignof(Movement));
    W->Gravities = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(Gravity), _Alignof(Gravity));
    W->Textures = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(uint16_t), _Alignof(uint16_t));
    W->Animations = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(Animation), _Alignof(Animation));
    W->CollisionBoxes = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(CollisionBox), _Alignof(CollisionBox));
    W->Healths = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(Health), _Alignof(Health));
    W->Jumps = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(Jump), _Alignof(Jump));
    W->AIs = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(AI), _Alignof(AI));

    W->TempGravityArray = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(uint16_t), _Alignof(uint16_t));
    W->TempTextureArray = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(uint16_t), _Alignof(uint16_t));
    W->TempAnimationArray = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(uint16_t), _Alignof(uint16_t));
    W->TempTileArray = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(uint16_t), _Alignof(uint16_t));
    W->TempEnemyArray = ArenaAlloc(&CurrentGame.GameArena, MaxEntityCount * sizeof(uint16_t), _Alignof(uint16_t));

    Enforce(W->Components && W->Actives
        && W->Spatials && W->Movements
        && W->Gravities && W->Textures
        && W->Animations && W->CollisionBoxes
        && W->Healths && W->Jumps
        && W->AIs

        && W->TempGravityArray && W->TempTextureArray
        && W->TempAnimationArray && W->TempTileArray
        && W->TempEnemyArray
        , "Failed to initialize component arrays");
}

void PlayerInit(void)
{
    uint16_t PID = CreateEntity();
    Enforce(PID == 0, "Player should always be loaded first");
    World* W = &CurrentGame.GameWorld;

    CurrentGame.GamePlayer = (Player) {
        .Character = Samurai,
        .ID = PID,
        .Speed = 8,
        .State = PlayerStateIdle,
        .UserInput = { 0 }
    };

    W->Components[PID] = CPlayer;

    W->Spatials[PID] = (Spatial) {
        .Position = { GetRenderWidth() * 0.5f, GetRenderHeight() * 0.5f },
        .Scale = 1.5f
    };

    W->Animations[PID] = (Animation) {
        .ID = SamuraiIdle,
        .CurrentFrame = 0,
        .FramesPassed = 0
    };

    float Scale = W->Spatials[PID].Scale;
    Rectangle FirstFrame = CurrentGame.AnimationMDArray[SamuraiIdle].DrawRegion[0];

    W->CollisionBoxes[PID] = (CollisionBox) {
        .Width = FirstFrame.width * Scale,
        .Height = FirstFrame.height * Scale
    };

    W->Movements[PID] = (Movement) {
        .Magnitude = { 0.0f, 0.0f },
        .Direction = { 1.0f, 1.0f },
        .PreviousPosition = { GetRenderWidth() * 0.5f, GetRenderHeight() * 0.5f }
    };

    W->Gravities[PID] = (Gravity) {
        .Acceleration = 0.5f,
        .MaxVelocity = 20.0f
    };

    W->Healths[PID] = (Health) {
        .Max = 10000,
        .Current = 10000
    };

    W->Jumps[PID] = (Jump) {
        .InitialVelocity = 16,
        .CanJump = false
    };
}

void GameInput(void)
{
    CurrentGame.GamePlayer.UserInput = (Input) {
        .Z = IsKeyPressed(KEY_Z),
        .X = IsKeyPressed(KEY_X),
        .C = IsKeyPressed(KEY_C),
        .Up = IsKeyDown(KEY_UP),
        .Down = IsKeyDown(KEY_DOWN),
        .Left = IsKeyDown(KEY_LEFT),
        .Right = IsKeyDown(KEY_RIGHT)
    };
}

void LogMemoryUsed(void)
{
    Arena* A = &CurrentGame.GameArena;
    size_t Used = (size_t)(A->Current - A->Start);
    float Percentage = (float)Used * 100.0f / (float)A->Size;
    TraceLog(LOG_INFO, "Memory used: %zu out of %zu, %.2f %", Used, A->Size, Percentage);
}

void SwitchCharacter(void)
{
    uint16_t PID = CurrentGame.GamePlayer.ID;
    uint16_t State = CurrentGame.GamePlayer.State;
    Animation* A = &CurrentGame.GameWorld.Animations[PID];

    A->CurrentFrame = 0;
    A->FramesPassed = 0;

    switch (CurrentGame.GamePlayer.Character)
    {
    case Samurai:
    {
        A->ID = State == PlayerStateIdle ? HunterIdle : HunterRun;
        CurrentGame.GamePlayer.Character = Hunter;
        break;
    }
    case Hunter:
    {
        A->ID = State == PlayerStateIdle ? FighterIdle : FighterRun;
        CurrentGame.GamePlayer.Character = Fighter;
        break;
    }
    case Fighter:
    {
        A->ID = State == PlayerStateIdle ? SamuraiIdle : SamuraiRun;
        CurrentGame.GamePlayer.Character = Samurai;
        break;
    }
    default:
    {
        Enforce(false, "Invalid character detected");
        break;
    }
    }
}
