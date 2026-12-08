#include <Game.h>
#include <Assets.h>
#include <Utils.h>

#define AlphaThreshold 128.0f

void LoadAnimationMetadata(const char* Name, AnimationIndex ID, uint16_t Duration)
{
    Image I = LoadImage(Name);
    Enforce(IsImageValid(I), "Failed to load image for animation");

    AnimationMetadata* MD = &CurrentGame.AnimationMDArray[ID];

    *MD = (AnimationMetadata) {
        .SpriteSheet = LoadTextureFromImage(I),
        .FrameCount = I.width / I.height,
        .FrameDuration = Duration,
        .DrawRegion = ArenaAlloc(
            &CurrentGame.GameArena,
            (I.width / I.height) * sizeof(Rectangle),
            _Alignof(Rectangle)
        )
    };

    Enforce(
        MD->DrawRegion
        && IsTextureValid(MD->SpriteSheet),
        "Failed to load texture from image"
    );

    for (uint16_t i = 0; i < MD->FrameCount; i++)
    {
        Rectangle FrameRectangle = {
            .x = I.height * i,
            .y = 0.0f,
            .width = I.height,
            .height = I.height
        };

        Image Frame = ImageFromImage(I, FrameRectangle);
        Rectangle AlphaBorder = GetImageAlphaBorder(Frame, AlphaThreshold);
        MD->DrawRegion[i] = AlphaBorder;

        UnloadImage(Frame);
    }

    UnloadImage(I);
}

void LoadAssets(void)
{
    // Animations have blank alpha padding for most images, which makes things unnecessarily difficult
    // so the offsets and drawable regions of each frame need to be stored in the metadata
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Attack_1.png", ShadowAttack1, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Attack_2.png", ShadowAttack2, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Attack_3.png", ShadowAttack3, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Defend.png", ShadowDefend, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Hurt.png", ShadowHurt, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Idle.png", ShadowIdle, 12);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Invisibility.png", ShadowInvisibility, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Jump.png", ShadowJump, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Move.png", ShadowMove, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Teleport_1.png", ShadowTeleport1, 5);
    LoadAnimationMetadata(AssetPath "animations/bosses/shadow/Teleport_2.png", ShadowTeleport2, 5);
    LoadAnimationMetadata(AssetPath "animations/fighter/Attack_1.png", FighterAttack1, 5);
    LoadAnimationMetadata(AssetPath "animations/fighter/Attack_2.png", FighterAttack2, 20);
    LoadAnimationMetadata(AssetPath "animations/fighter/Attack_3.png", FighterAttack3, 20);
    LoadAnimationMetadata(AssetPath "animations/fighter/Dead.png", FighterDead, 20);
    LoadAnimationMetadata(AssetPath "animations/fighter/Hurt.png", FighterHurt, 20);
    LoadAnimationMetadata(AssetPath "animations/fighter/Idle.png", FighterIdle, 12);
    LoadAnimationMetadata(AssetPath "animations/fighter/Jump.png", FighterJump, 8);
    LoadAnimationMetadata(AssetPath "animations/fighter/Run.png", FighterRun, 5);
    LoadAnimationMetadata(AssetPath "animations/fighter/Shield.png", FighterShield, 6);
    LoadAnimationMetadata(AssetPath "animations/fighter/Walk.png", FighterWalk, 5);
    LoadAnimationMetadata(AssetPath "animations/misc/Chest.png", Chest, 20);
    LoadAnimationMetadata(AssetPath "animations/misc/Coin.png", Coin, 20);
    LoadAnimationMetadata(AssetPath "animations/misc/Flag.png", Flag, 20);
    LoadAnimationMetadata(AssetPath "animations/misc/Rune.png", Rune, 20);
    LoadAnimationMetadata(AssetPath "animations/samurai/Attack_1.png", SamuraiAttack1, 5);
    LoadAnimationMetadata(AssetPath "animations/samurai/Attack_2.png", SamuraiAttack2, 20);
    LoadAnimationMetadata(AssetPath "animations/samurai/Attack_3.png", SamuraiAttack3, 20);
    LoadAnimationMetadata(AssetPath "animations/samurai/Dead.png", SamuraiDead, 20);
    LoadAnimationMetadata(AssetPath "animations/samurai/Hurt.png", SamuraiHurt, 20);
    LoadAnimationMetadata(AssetPath "animations/samurai/Idle.png", SamuraiIdle, 12);
    LoadAnimationMetadata(AssetPath "animations/samurai/Jump.png", SamuraiJump, 8);
    LoadAnimationMetadata(AssetPath "animations/samurai/Run.png", SamuraiRun, 5);
    LoadAnimationMetadata(AssetPath "animations/samurai/Shield.png", SamuraiShield, 6);
    LoadAnimationMetadata(AssetPath "animations/samurai/Walk.png", SamuraiWalk, 5);
    LoadAnimationMetadata(AssetPath "animations/hunter/Attack_1.png", HunterAttack1, 5);
    LoadAnimationMetadata(AssetPath "animations/hunter/Attack_2.png", HunterAttack2, 20);
    LoadAnimationMetadata(AssetPath "animations/hunter/Attack_3.png", HunterAttack3, 20);
    LoadAnimationMetadata(AssetPath "animations/hunter/Dead.png", HunterDead, 20);
    LoadAnimationMetadata(AssetPath "animations/hunter/Hurt.png", HunterHurt, 20);
    LoadAnimationMetadata(AssetPath "animations/hunter/Idle.png", HunterIdle, 12);
    LoadAnimationMetadata(AssetPath "animations/hunter/Jump.png", HunterJump, 8);
    LoadAnimationMetadata(AssetPath "animations/hunter/Run.png", HunterRun, 5);
    LoadAnimationMetadata(AssetPath "animations/hunter/Shield.png", HunterShield, 3);
    LoadAnimationMetadata(AssetPath "animations/hunter/Walk.png", HunterWalk, 5);
    LoadAnimationMetadata(AssetPath "animations/enemies/yellow_ninja/attack.png", YellowNinjaAttack, 8);
    LoadAnimationMetadata(AssetPath "animations/enemies/yellow_ninja/death.png", YellowNinjaDeath, 8);
    LoadAnimationMetadata(AssetPath "animations/enemies/yellow_ninja/hit.png", YellowNinjaHit, 8);
    LoadAnimationMetadata(AssetPath "animations/enemies/yellow_ninja/idle.png", YellowNinjaIdle, 8);
    LoadAnimationMetadata(AssetPath "animations/enemies/yellow_ninja/walk.png", YellowNinjaWalk, 8);
    LoadAnimationMetadata(AssetPath "animations/enemies/yellow_ninja/whitehit.png", YellowNinjaWhiteHit, 8);

    // Load Textures
    CurrentGame.TextureArray[BGFull] = LoadTexture(AssetPath "background/Background.png");
    CurrentGame.TextureArray[BGLayer1] = LoadTexture(AssetPath "background/layer1.png");
    CurrentGame.TextureArray[BGLayer2] = LoadTexture(AssetPath "background/layer2.png");
    CurrentGame.TextureArray[BGLayer3] = LoadTexture(AssetPath "background/layer3.png");
    CurrentGame.TextureArray[BGLayer4] = LoadTexture(AssetPath "background/layer4.png");
    CurrentGame.TextureArray[BGLayer5] = LoadTexture(AssetPath "background/layer5.png");
    CurrentGame.TextureArray[Box1] = LoadTexture(AssetPath "objects/boxes/1.png");
    CurrentGame.TextureArray[Box2] = LoadTexture(AssetPath "objects/boxes/2.png");
    CurrentGame.TextureArray[Box3] = LoadTexture(AssetPath "objects/boxes/3.png");
    CurrentGame.TextureArray[Box4] = LoadTexture(AssetPath "objects/boxes/4.png");
    CurrentGame.TextureArray[Box5] = LoadTexture(AssetPath "objects/boxes/5.png");
    CurrentGame.TextureArray[Box6] = LoadTexture(AssetPath "objects/boxes/6.png");
    CurrentGame.TextureArray[Bush1] = LoadTexture(AssetPath "objects/bushes/1.png");
    CurrentGame.TextureArray[Bush2] = LoadTexture(AssetPath "objects/bushes/2.png");
    CurrentGame.TextureArray[Bush3] = LoadTexture(AssetPath "objects/bushes/3.png");
    CurrentGame.TextureArray[Bush4] = LoadTexture(AssetPath "objects/bushes/4.png");
    CurrentGame.TextureArray[Bush5] = LoadTexture(AssetPath "objects/bushes/5.png");
    CurrentGame.TextureArray[Bush6] = LoadTexture(AssetPath "objects/bushes/6.png");
    CurrentGame.TextureArray[Bush7] = LoadTexture(AssetPath "objects/bushes/7.png");
    CurrentGame.TextureArray[Bush8] = LoadTexture(AssetPath "objects/bushes/8.png");
    CurrentGame.TextureArray[Bush9] = LoadTexture(AssetPath "objects/bushes/9.png");
    CurrentGame.TextureArray[Fence1] = LoadTexture(AssetPath "objects/fence/1.png");
    CurrentGame.TextureArray[Fence2] = LoadTexture(AssetPath "objects/fence/2.png");
    CurrentGame.TextureArray[Fence3] = LoadTexture(AssetPath "objects/fence/3.png");
    CurrentGame.TextureArray[Grass1] = LoadTexture(AssetPath "objects/grass/01.png");
    CurrentGame.TextureArray[Grass2] = LoadTexture(AssetPath "objects/grass/02.png");
    CurrentGame.TextureArray[Grass3] = LoadTexture(AssetPath "objects/grass/03.png");
    CurrentGame.TextureArray[Grass4] = LoadTexture(AssetPath "objects/grass/04.png");
    CurrentGame.TextureArray[Grass5] = LoadTexture(AssetPath "objects/grass/05.png");
    CurrentGame.TextureArray[Grass6] = LoadTexture(AssetPath "objects/grass/06.png");
    CurrentGame.TextureArray[Grass7] = LoadTexture(AssetPath "objects/grass/07.png");
    CurrentGame.TextureArray[Grass8] = LoadTexture(AssetPath "objects/grass/08.png");
    CurrentGame.TextureArray[Grass9] = LoadTexture(AssetPath "objects/grass/09.png");
    CurrentGame.TextureArray[Grass10] = LoadTexture(AssetPath "objects/grass/10.png");
    CurrentGame.TextureArray[Ladder1] = LoadTexture(AssetPath "objects/ladders/1.png");
    CurrentGame.TextureArray[Ladder2] = LoadTexture(AssetPath "objects/ladders/2.png");
    CurrentGame.TextureArray[Ladder3] = LoadTexture(AssetPath "objects/ladders/3.png");
    CurrentGame.TextureArray[Ladder4] = LoadTexture(AssetPath "objects/ladders/4.png");
    CurrentGame.TextureArray[Ladder5] = LoadTexture(AssetPath "objects/ladders/5.png");
    CurrentGame.TextureArray[Ladder6] = LoadTexture(AssetPath "objects/ladders/6.png");
    CurrentGame.TextureArray[Pointer1] = LoadTexture(AssetPath "objects/pointers/1.png");
    CurrentGame.TextureArray[Pointer2] = LoadTexture(AssetPath "objects/pointers/2.png");
    CurrentGame.TextureArray[Pointer3] = LoadTexture(AssetPath "objects/pointers/3.png");
    CurrentGame.TextureArray[Pointer4] = LoadTexture(AssetPath "objects/pointers/4.png");
    CurrentGame.TextureArray[Pointer5] = LoadTexture(AssetPath "objects/pointers/5.png");
    CurrentGame.TextureArray[Pointer6] = LoadTexture(AssetPath "objects/pointers/6.png");
    CurrentGame.TextureArray[Pointer7] = LoadTexture(AssetPath "objects/pointers/7.png");
    CurrentGame.TextureArray[Pointer8] = LoadTexture(AssetPath "objects/pointers/8.png");
    CurrentGame.TextureArray[Ridge1] = LoadTexture(AssetPath "objects/ridges/1.png");
    CurrentGame.TextureArray[Ridge2] = LoadTexture(AssetPath "objects/ridges/2.png");
    CurrentGame.TextureArray[Ridge3] = LoadTexture(AssetPath "objects/ridges/3.png");
    CurrentGame.TextureArray[Ridge4] = LoadTexture(AssetPath "objects/ridges/4.png");
    CurrentGame.TextureArray[Ridge5] = LoadTexture(AssetPath "objects/ridges/5.png");
    CurrentGame.TextureArray[Ridge6] = LoadTexture(AssetPath "objects/ridges/6.png");
    CurrentGame.TextureArray[Stone1] = LoadTexture(AssetPath "objects/stones/1.png");
    CurrentGame.TextureArray[Stone2] = LoadTexture(AssetPath "objects/stones/2.png");
    CurrentGame.TextureArray[Stone3] = LoadTexture(AssetPath "objects/stones/3.png");
    CurrentGame.TextureArray[Stone4] = LoadTexture(AssetPath "objects/stones/4.png");
    CurrentGame.TextureArray[Stone5] = LoadTexture(AssetPath "objects/stones/5.png");
    CurrentGame.TextureArray[Tree1] = LoadTexture(AssetPath "objects/trees/1.png");
    CurrentGame.TextureArray[Tree2] = LoadTexture(AssetPath "objects/trees/2.png");
    CurrentGame.TextureArray[Tree3] = LoadTexture(AssetPath "objects/trees/3.png");
    CurrentGame.TextureArray[Willow1] = LoadTexture(AssetPath "objects/willows/1.png");
    CurrentGame.TextureArray[Willow2] = LoadTexture(AssetPath "objects/willows/2.png");
    CurrentGame.TextureArray[Willow3] = LoadTexture(AssetPath "objects/willows/3.png");
    CurrentGame.TextureArray[Tile1] = LoadTexture(AssetPath "tiles/Tile_01.png");
    CurrentGame.TextureArray[Tile2] = LoadTexture(AssetPath "tiles/Tile_02.png");
    CurrentGame.TextureArray[Tile3] = LoadTexture(AssetPath "tiles/Tile_03.png");
    CurrentGame.TextureArray[Tile4] = LoadTexture(AssetPath "tiles/Tile_04.png");
    CurrentGame.TextureArray[Tile5] = LoadTexture(AssetPath "tiles/Tile_05.png");
    CurrentGame.TextureArray[Tile6] = LoadTexture(AssetPath "tiles/Tile_06.png");
    CurrentGame.TextureArray[Tile7] = LoadTexture(AssetPath "tiles/Tile_07.png");
    CurrentGame.TextureArray[Tile8] = LoadTexture(AssetPath "tiles/Tile_08.png");
    CurrentGame.TextureArray[Tile9] = LoadTexture(AssetPath "tiles/Tile_09.png");
    CurrentGame.TextureArray[Tile10] = LoadTexture(AssetPath "tiles/Tile_10.png");
    CurrentGame.TextureArray[Tile11] = LoadTexture(AssetPath "tiles/Tile_11.png");
    CurrentGame.TextureArray[Tile12] = LoadTexture(AssetPath "tiles/Tile_12.png");
    CurrentGame.TextureArray[Tile13] = LoadTexture(AssetPath "tiles/Tile_13.png");
    CurrentGame.TextureArray[Tile14] = LoadTexture(AssetPath "tiles/Tile_14.png");
    CurrentGame.TextureArray[Tile15] = LoadTexture(AssetPath "tiles/Tile_15.png");
    CurrentGame.TextureArray[Tile16] = LoadTexture(AssetPath "tiles/Tile_16.png");
    CurrentGame.TextureArray[Tile17] = LoadTexture(AssetPath "tiles/Tile_17.png");
    CurrentGame.TextureArray[Tile18] = LoadTexture(AssetPath "tiles/Tile_18.png");
    CurrentGame.TextureArray[Tile19] = LoadTexture(AssetPath "tiles/Tile_19.png");
    CurrentGame.TextureArray[Tile20] = LoadTexture(AssetPath "tiles/Tile_20.png");
    CurrentGame.TextureArray[Tile21] = LoadTexture(AssetPath "tiles/Tile_21.png");
    CurrentGame.TextureArray[Tile22] = LoadTexture(AssetPath "tiles/Tile_22.png");
    CurrentGame.TextureArray[Tile23] = LoadTexture(AssetPath "tiles/Tile_23.png");
    CurrentGame.TextureArray[Tile24] = LoadTexture(AssetPath "tiles/Tile_24.png");
    CurrentGame.TextureArray[Tile25] = LoadTexture(AssetPath "tiles/Tile_25.png");
    CurrentGame.TextureArray[Tile26] = LoadTexture(AssetPath "tiles/Tile_26.png");
    CurrentGame.TextureArray[Tile27] = LoadTexture(AssetPath "tiles/Tile_27.png");
    CurrentGame.TextureArray[Tile28] = LoadTexture(AssetPath "tiles/Tile_28.png");
    CurrentGame.TextureArray[Tile29] = LoadTexture(AssetPath "tiles/Tile_29.png");
    CurrentGame.TextureArray[Tile30] = LoadTexture(AssetPath "tiles/Tile_30.png");
    CurrentGame.TextureArray[Tile31] = LoadTexture(AssetPath "tiles/Tile_31.png");
    CurrentGame.TextureArray[Tile32] = LoadTexture(AssetPath "tiles/Tile_32.png");
    CurrentGame.TextureArray[Tile33] = LoadTexture(AssetPath "tiles/Tile_33.png");
    CurrentGame.TextureArray[Tile34] = LoadTexture(AssetPath "tiles/Tile_34.png");
    CurrentGame.TextureArray[Tile35] = LoadTexture(AssetPath "tiles/Tile_35.png");
    CurrentGame.TextureArray[Tile36] = LoadTexture(AssetPath "tiles/Tile_36.png");
    CurrentGame.TextureArray[Tile37] = LoadTexture(AssetPath "tiles/Tile_37.png");
    CurrentGame.TextureArray[Tile38] = LoadTexture(AssetPath "tiles/Tile_38.png");
    CurrentGame.TextureArray[Tile39] = LoadTexture(AssetPath "tiles/Tile_39.png");
    CurrentGame.TextureArray[Tile40] = LoadTexture(AssetPath "tiles/Tile_40.png");
    CurrentGame.TextureArray[Tile41] = LoadTexture(AssetPath "tiles/Tile_41.png");
    CurrentGame.TextureArray[Tile42] = LoadTexture(AssetPath "tiles/Tile_42.png");
    CurrentGame.TextureArray[Tile43] = LoadTexture(AssetPath "tiles/Tile_43.png");
    CurrentGame.TextureArray[Tile44] = LoadTexture(AssetPath "tiles/Tile_44.png");
    CurrentGame.TextureArray[Tile45] = LoadTexture(AssetPath "tiles/Tile_45.png");
    CurrentGame.TextureArray[Tile46] = LoadTexture(AssetPath "tiles/Tile_46.png");
    CurrentGame.TextureArray[Tile47] = LoadTexture(AssetPath "tiles/Tile_47.png");
    CurrentGame.TextureArray[Tile48] = LoadTexture(AssetPath "tiles/Tile_48.png");
    CurrentGame.TextureArray[Tile49] = LoadTexture(AssetPath "tiles/Tile_49.png");
    CurrentGame.TextureArray[Tile50] = LoadTexture(AssetPath "tiles/Tile_50.png");
    CurrentGame.TextureArray[Tile51] = LoadTexture(AssetPath "tiles/Tile_51.png");
    CurrentGame.TextureArray[Tile52] = LoadTexture(AssetPath "tiles/Tile_52.png");
    CurrentGame.TextureArray[Tile53] = LoadTexture(AssetPath "tiles/Tile_53.png");
    CurrentGame.TextureArray[Tile54] = LoadTexture(AssetPath "tiles/Tile_54.png");
    CurrentGame.TextureArray[Tile55] = LoadTexture(AssetPath "tiles/Tile_55.png");
    CurrentGame.TextureArray[Tile56] = LoadTexture(AssetPath "tiles/Tile_56.png");
    CurrentGame.TextureArray[Tile57] = LoadTexture(AssetPath "tiles/Tile_57.png");
    CurrentGame.TextureArray[Tile58] = LoadTexture(AssetPath "tiles/Tile_58.png");
    CurrentGame.TextureArray[Tile59] = LoadTexture(AssetPath "tiles/Tile_59.png");
    CurrentGame.TextureArray[Tile60] = LoadTexture(AssetPath "tiles/Tile_60.png");
}
