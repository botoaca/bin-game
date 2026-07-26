#include <stddef.h>
#include <stdint.h>
#include <raylib.h>
#include <raymath.h>

#define _PIHNEA_DEBUG 0

#define WINDOW_WIDTH  1280
#define WINDOW_HEIGHT 720
#define GAME_FPS      60

#define ZOOM_FACTOR  2
#define FRAME_WIDTH  WINDOW_WIDTH * ZOOM_FACTOR
#define FRAME_HEIGHT WINDOW_HEIGHT * ZOOM_FACTOR

typedef enum {
    GROUND_TILE_SINGLE,         // □
    GROUND_TILE_WIDE_LEFT,      // ⊏
    GROUND_TILE_WIDE_MIDDLE,    // ═
    GROUND_TILE_WIDE_RIGHT,     // ⊐
    GROUND_TILE_TALL_TOP,       // ⊓
    GROUND_TILE_TALL_MIDDLE,    // ║
    GROUND_TILE_TALL_BOTTOM,    // ⊔
    GROUND_TILE_TOP_LEFT,       // ┌
    GROUND_TILE_TOP_MIDDLE,     // ─
    GROUND_TILE_TOP_RIGHT,      // ┐
    GROUND_TILE_MIDDLE_LEFT,    // │
    GROUND_TILE_MIDDLE,         // ■
    GROUND_TILE_MIDDLE_RIGHT,   // │
    GROUND_TILE_BOTTOM_LEFT,    // └
    GROUND_TILE_BOTTOM_MIDDLE,  // ─
    GROUND_TILE_BOTTOM_RIGHT,   // ┘
    GROUND_TILE_TYPE_COUNT
} GroundTileType;

typedef struct {
    Texture2D tex;
    Rectangle frame_recs[GROUND_TILE_TYPE_COUNT];
    int       tile_width;
    int       tile_height;
} SpriteGroundTilemap;

void ground_tilemap_init(SpriteGroundTilemap* tilemap) {
    tilemap->tex = LoadTexture("assets/ground_tiles.png");
    SetTextureFilter(tilemap->tex, TEXTURE_FILTER_BILINEAR);
    float w = tilemap->tex.width;
    float h = tilemap->tex.height;
    int   c = GROUND_TILE_TYPE_COUNT;
    for (int i = 0; i < GROUND_TILE_TYPE_COUNT; ++i)
    {
        tilemap->frame_recs[i] = (Rectangle){
            i * w / c,
            0.0f,
            w / c,
            h
        };
    }
    tilemap->tile_width = w / c;
    tilemap->tile_height = h;
}

/*
void ground_tilemap_draw_tile(SpriteGroundTilemap* tilemap, GroundTileType type, Vector2 pos) {
    DrawTextureRec(tilemap->tex, tilemap->frame_recs[type], pos, WHITE);
}
*/

void ground_tilemap_draw_rec(SpriteGroundTilemap tilemap, Rectangle rec)
{
    Vector2 pos = {rec.x, rec.y};
    int tw = tilemap.tile_width;
    int th = tilemap.tile_height;

    int width  = (int)(rec.width / tw);
    int height = (int)(rec.height / th);

    if (width == 1 && height == 1)
    {
        DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_SINGLE], pos, WHITE);
    }
    else if (width > 1 && height == 1)
    {
        // left
        DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_WIDE_LEFT], pos, WHITE);

        // middle
        for (int i = 1; i < width - 1; ++i)
        {
            DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_WIDE_MIDDLE], (Vector2){ pos.x + tw * i, pos.y }, WHITE);
        }

        // right
        DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_WIDE_RIGHT], (Vector2){ pos.x + tw * (width - 1), pos.y }, WHITE);
    }
    else if (width == 1 && height > 1)
    {
        // top
        DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_TALL_TOP], pos, WHITE);

        // middle
        for (int i = 1; i < height - 1; ++i)
        {
            DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_TALL_MIDDLE], (Vector2){ pos.x, pos.y + tw * i }, WHITE);
        }

        // bottom
        DrawTextureRec(tilemap.tex,tilemap.frame_recs[GROUND_TILE_TALL_BOTTOM], (Vector2){ pos.x, pos.y + tw * (height - 1) }, WHITE);
    }
    else if (width > 1 && height > 1)
    {
        // top left
        DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_TOP_LEFT], pos, WHITE);

        // top
        for (int i = 1; i < width - 1; ++i)
        {
            DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_TOP_MIDDLE], (Vector2){ pos.x + tw * i, pos.y }, WHITE);
        }

        // top right
        DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_TOP_RIGHT], (Vector2){ pos.x + tw * (width - 1), pos.y }, WHITE);

        // left
        for (int i = 1; i < height - 1; ++i)
        {
            DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_MIDDLE_LEFT], (Vector2){ pos.x, pos.y + tw * i }, WHITE);
        }

        // center
        for (int y = 1; y < height - 1; ++y)
        {
            for (int x = 1; x < width - 1; ++x)
            {
                DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_MIDDLE], (Vector2){ pos.x + tw * x, pos.y + tw * y }, WHITE);
            }
        }

        // right
        for (int i = 1; i < height - 1; ++i)
        {
            DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_MIDDLE_RIGHT], (Vector2){ pos.x + tw * (width - 1), pos.y + tw * i }, WHITE);
        }

        // bottom left
        DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_BOTTOM_LEFT], (Vector2){ pos.x, pos.y + tw * (height - 1) }, WHITE);

        // bottom
        for (int i = 1; i < width - 1; ++i)
        {
            DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_BOTTOM_MIDDLE], (Vector2){ pos.x + tw * i, pos.y + tw * (height - 1) }, WHITE);
        }

        // bottom right
        DrawTextureRec(tilemap.tex, tilemap.frame_recs[GROUND_TILE_BOTTOM_RIGHT], (Vector2){ pos.x + tw * (width - 1), pos.y + tw * (height - 1) }, WHITE);
    }
}

#define TILE_SIZE 200
#define TW_X(x) ((x) * TILE_SIZE)
#define TW_Y(y) ((y) * TILE_SIZE)
Rectangle GLOBAL_LEVEL[] = {
    {0, 0, TW_X(5), TW_Y(2)},
    {FRAME_WIDTH - TW_X(5), 0, TW_X(5), TW_Y(2)},
    {FRAME_WIDTH / 2 - TW_X(1), FRAME_HEIGHT / 2 + TW_Y(1), TW_X(2), TW_Y(1)},
    {0, TW_Y(6), TW_X(4), TW_Y(2)},
    {FRAME_WIDTH - TW_X(4), TW_Y(6), TW_X(4), TW_Y(2)}
};
const size_t GLOBAL_LEVEL_SIZE = sizeof(GLOBAL_LEVEL) / sizeof(Rectangle);
#define LEVEL_TELEP_IN_LOW_MAX FRAME_HEIGHT
#define LEVEL_TELEP_IN_HIGH_MAX 0
#define LEVEL_TELEP_OUT_VECTOR2 (Vector2){FRAME_WIDTH / 2 - TW_X(0.5), 0}

typedef struct {
    Texture2D tex;
    Rectangle frame_rec;

    int frames_count;
    int frames_speed;
    
    int current_frame;
    int frame_timer;
} SpriteAnimation;

void animation_init(SpriteAnimation* anim, const char* path, int frames_count, int frames_speed) {
    anim->tex           = LoadTexture(path);
    SetTextureFilter(anim->tex, TEXTURE_FILTER_BILINEAR);
    anim->frames_count  = frames_count;
    anim->frames_speed  = frames_speed;
    anim->current_frame = 0;
    anim->frame_timer   = 0;

    anim->frame_rec = (Rectangle){
        0.0f,
        0.0f,
        (float)anim->tex.width / frames_count,
        (float)anim->tex.height
    };
}

void animation_set_frame(SpriteAnimation* anim, int frame) {
    if (frame < 0 && frame >= anim->frames_count) return;
    anim->current_frame = frame;
    anim->frame_rec.x = frame * anim->frame_rec.width;
}

void animation_update(SpriteAnimation* anim) {
    anim->frame_timer++;

    if (anim->frame_timer >= GAME_FPS / anim->frames_speed)
    {
        anim->frame_timer = 0;
        anim->current_frame++;
        if (anim->current_frame >= anim->frames_count) anim->current_frame = 0;

        anim->frame_rec.x = anim->current_frame * anim->frame_rec.width;
    }
}

typedef enum {
    PLAYER_IDLE,
    PLAYER_WALK,
    PLAYER_JUMP,
    PLAYER_STATE_COUNT
} PlayerState;

typedef enum {
    PLAYER_FACING_RIGHT,
    PLAYER_FACING_LEFT
} PlayerFacing;

typedef enum {
    PLAYER_CONTROLS_WASD,
    PLAYER_CONTROLS_ARWS
} PlayerControlsSchema;

typedef struct {
    Texture2D tex;
    Vector2   pos;
    Color     tint;
} PlayerIndicator;

void player_indicator_init(PlayerIndicator* indicator, Color tint) {
    indicator->tex  = LoadTexture("assets/player/here.png");
    SetTextureFilter(indicator->tex, TEXTURE_FILTER_BILINEAR);
    SetTextureWrap(indicator->tex, TEXTURE_WRAP_CLAMP);
    indicator->tint = tint;
    indicator->pos  = (Vector2){0, 0};
}

typedef struct {
    SpriteAnimation anim;
    Vector2         pos;
    Color           tint;
} PlayerHealthRing;

void player_health_ring_init(PlayerHealthRing* ring, Vector2 pos, Color tint) {
    animation_init(&ring->anim, "assets/player/ring.png", 4, 0);
    animation_set_frame(&ring->anim, 4); // irrelevant
    ring->tint = WHITE; (void)tint;
    ring->pos  = (Vector2){
        pos.x - ring->anim.frame_rec.width / 2,
        pos.y - ring->anim.frame_rec.height / 2
    };
}

#define PLAYER_1_STARTING_POSITION    (Vector2){TW_X(0.5), FRAME_HEIGHT - TW_X(2.5)}
#define PLAYER_2_STARTING_POSITION    (Vector2){FRAME_WIDTH - TW_X(1) - TW_X(0.5), FRAME_HEIGHT - TW_X(2.5)}
#define PLAYER_1_HEALTH_RING_POSITION (Vector2){TW_X(1), TW_Y(1)}
#define PLAYER_2_HEALTH_RING_POSITION (Vector2){FRAME_WIDTH - TW_X(1), TW_Y(1)}

#define PLAYER_BASE_SPEED 800.0f
#define PLAYER_GRAVITY    1500.f
#define PLAYER_JUMP_SPEED 1000.f
#define PLAYER_HITBOX_W   150
#define PLAYER_HITBOX_H   180

typedef struct {
    Vector2 pos;
    Vector2 vel;
    float   speed;
    bool    grounded;

    unsigned int health;
    
    SpriteAnimation      anims[PLAYER_STATE_COUNT];
    PlayerState          state;
    PlayerFacing         facing;
    PlayerControlsSchema controls_schema;
    PlayerIndicator*     indicator;
    PlayerHealthRing*    ring;
} Player;

void player_init(Player* player, Vector2 pos, float speed, PlayerControlsSchema controls_schema, PlayerFacing facing, PlayerIndicator* indicator, PlayerHealthRing* ring) {
    player->pos             = pos;
    player->vel             = Vector2Zero();
    player->speed           = speed;
    player->grounded        = false;
    player->health          = 3;
    animation_init(&player->anims[PLAYER_IDLE], "assets/player/idle.png", 7, 16);
    animation_init(&player->anims[PLAYER_WALK], "assets/player/walk.png", 4, 20);
    animation_init(&player->anims[PLAYER_JUMP], "assets/player/jump.png", 4, 20);
    player->state           = PLAYER_IDLE;
    player->facing          = facing;
    player->controls_schema = controls_schema;
    player->indicator       = indicator;
    player->ring            = ring;
}

bool player_damage(Player* player) // -> dead?
{
    if (player->health > 0)
    {
        player->health -= 1;
        (void)0;
    }
    if (player->health == 0) return true;
    return false;
}

void player_change_state(Player* player, PlayerState state) {
    if (player->state == state) return;
    player->state         = state;
    SpriteAnimation* anim = &player->anims[state];
    anim->current_frame   = 0;
    anim->frame_timer     = 0;
    anim->frame_rec.x     = 0;
}

Rectangle player_hitbox(Player* player) {
    return (Rectangle){
        player->pos.x,
        player->pos.y,
        PLAYER_HITBOX_W,
        PLAYER_HITBOX_H
    };
}

void player_collide_with_level(Player* player) {
    player->grounded = false;
    Rectangle hb     = player_hitbox(player);

    for (size_t i = 0; i < GLOBAL_LEVEL_SIZE; ++i)
    {
        if (!CheckCollisionRecs(hb, GLOBAL_LEVEL[i])) continue;

        float left   = (hb.x + hb.width) - GLOBAL_LEVEL[i].x;
        float right  = (GLOBAL_LEVEL[i].x + GLOBAL_LEVEL[i].width) - hb.x;
        float top    = (hb.y + hb.height) - GLOBAL_LEVEL[i].y;
        float bottom = (GLOBAL_LEVEL[i].y + GLOBAL_LEVEL[i].height) - hb.y;
        
        float overlap_x = left < right ? left : -right;
        float overlap_y = top < bottom ? top : -bottom;

        // compare overlap ratios against velocity direction to avoid false corner pops
        if (fabsf(overlap_x) < fabsf(overlap_y))
        {
            player->pos.x -= overlap_x;
            player->vel.x  = 0;
        }
        else
        {
            player->pos.y -= overlap_y;
            
            if (overlap_y > 0 && player->vel.y >= 0) // heading downwards -> landed on top of level object
            {
                player->grounded = true;
                player->vel.y    = 0;
            }
            
            else if (overlap_y < 0 && player->vel.y < 0) // heading upwards -> hit bottom of level object
            {
                player->vel.y = 0;
            }
        }

        hb = player_hitbox(player);
    }
}

typedef struct {
    Texture2D tex;
    Vector2   pos;
    int       wins[2];
} Scoreboard;

void scoreboard_init(Scoreboard* sb, Vector2 pos) {
    sb->tex = LoadTexture("assets/sign.png");
    SetTextureFilter(sb->tex, TEXTURE_FILTER_BILINEAR);
    sb->pos = (Vector2){
        pos.x - sb->tex.width / 2,
        pos.y,
    };
    sb->wins[0] = sb->wins[1] = 0;
}

void scoreboard_draw(Scoreboard* sb) {
    DrawTextureV(sb->tex, sb->pos, WHITE);

    const char* to_print = TextFormat("%d:%d", sb->wins[0], sb->wins[1]);
    int font_size = 48 * ZOOM_FACTOR;
    int text_size = MeasureText(to_print, font_size);

    Vector2 draw_pos = {
        sb->pos.x + sb->tex.width / 2 - text_size / 2,
        sb->pos.y + sb->tex.height / 2 - font_size / 2 + 70
    };
    
    DrawText(to_print, draw_pos.x, draw_pos.y, font_size, WHITE); 
}

static inline void reset(Player* p1, Player* p2, unsigned int winner, Scoreboard* sb) {
    sb->wins[winner - 1]++;
    p1->pos = PLAYER_1_STARTING_POSITION;
    p2->pos = PLAYER_2_STARTING_POSITION;
    p1->vel = Vector2Zero();
    p2->vel = Vector2Zero();
    p1->facing = PLAYER_FACING_RIGHT;
    p2->facing = PLAYER_FACING_LEFT;
    p1->health = 3;
    p2->health = 3;
}

void players_process_collision_with_each_other(Player* p1, Player* p2, Scoreboard* sb) {
    Rectangle hb1 = player_hitbox(p1);
    Rectangle hb2 = player_hitbox(p2);

    if (!CheckCollisionRecs(hb1, hb2)) return;

    float left   = (hb1.x + hb1.width) - hb2.x;
    float right  = (hb2.x + hb2.width) - hb1.x;
    float top    = (hb1.y + hb1.height) - hb2.y;
    float bottom = (hb2.y + hb2.height) - hb1.y;

    float overlap_x = left < right ? left : -right;
    float overlap_y = top < bottom ? top : -bottom;

    // push players apart along the axis with the smallest overlap
    if (fabsf(overlap_x) < fabsf(overlap_y))
    {
        p1->pos.x -= overlap_x / 2.0f;
        p2->pos.x += overlap_x / 2.0f;
        
        p1->vel.x = 0;
        p2->vel.x = 0;
    }
    else
    {
        p1->pos.y -= overlap_y / 2.0f;
        p2->pos.y += overlap_y / 2.0f;

        // case 1: player 1 landed on top of player 2
        if (overlap_y > 0)
        {
            p1->vel.y = -PLAYER_JUMP_SPEED; // bounce player 1 up
            p2->vel.y = 0;

            // player 1 won
            if (player_damage(p2)) reset(p1, p2, 1, sb);
        }
        // case 2: player 2 landed on top of player 1
        else
        {
            p1->vel.y = 0;
            p2->vel.y = -PLAYER_JUMP_SPEED; // bounce player 2 up

            // player 2 won
            if (player_damage(p1)) reset(p1, p2, 2, sb);
        }
    }

    // re-resolve level collisions so players aren't pushed inside walls
    player_collide_with_level(p1);
    player_collide_with_level(p2);
}

void player_process(Player* player, float dt) {
    bool __right__ = false, __left__ = false, __jump__ = false;

    switch (player->controls_schema)
    {
        case PLAYER_CONTROLS_ARWS:
            __jump__  = IsKeyDown(KEY_UP);
            __left__  = IsKeyDown(KEY_LEFT);
            __right__ = IsKeyDown(KEY_RIGHT);
            break;
        case PLAYER_CONTROLS_WASD:
            __jump__  = IsKeyDown(KEY_W);
            __left__  = IsKeyDown(KEY_A);
            __right__ = IsKeyDown(KEY_D);
            break;
        default:
            break;
    }

    if (player->pos.y >= LEVEL_TELEP_IN_LOW_MAX) player->pos      = LEVEL_TELEP_OUT_VECTOR2;
    else if (player->pos.y < LEVEL_TELEP_IN_HIGH_MAX) player->pos = LEVEL_TELEP_OUT_VECTOR2;
    
    player->vel.x = 0.0f;

    if (__right__)
    {
        player->vel.x = player->speed;
        player->facing = PLAYER_FACING_RIGHT;
    }
    else if (__left__)
    {
        player->vel.x = -player->speed;
        player->facing = PLAYER_FACING_LEFT;
    }

    if (__jump__ && player->grounded)
    {
        player->vel.y = -PLAYER_JUMP_SPEED;
        player->grounded = false;
    }

    player->vel.y += PLAYER_GRAVITY * dt;

    player->pos.x += player->vel.x * dt;
    player->pos.y += player->vel.y * dt;

    player_collide_with_level(player);

    if (!player->grounded)
    {
        player_change_state(player, PLAYER_JUMP);
    }
    else if (player->vel.x != 0.0f)
    {
        player_change_state(player, PLAYER_WALK);
    }
    else
    {
        player_change_state(player, PLAYER_IDLE);
    }

    animation_update(&player->anims[player->state]);
}

void player_draw(Player* player) {
    SpriteAnimation* anim           = &player->anims[player->state];
    Rectangle        anim_frame_rec = anim->frame_rec;
    
    float sprite_w = anim->frame_rec.width;
    float sprite_h = anim->frame_rec.height;

    if (player->facing == PLAYER_FACING_LEFT)
    {
        anim_frame_rec.width *= -1;
    }

    Vector2 draw_pos = {
        player->pos.x + (PLAYER_HITBOX_W / 2.0f) - (sprite_w / 2.0f),
        player->pos.y + (PLAYER_HITBOX_H / 2.0f) - (sprite_h / 2.0f)
    };

    DrawTextureRec(anim->tex, anim_frame_rec, draw_pos, WHITE);
}

static inline float ping_pong(float time, float length) {
    float total    = time / length;
    int   cycle    = (int)total;
    float progress = total - cycle;
    return (cycle % 2 == 0) ? progress : (1.0f - progress);
}

void player_indicator_draw(Player* player) {
    float time_offset = ((uintptr_t)player % 10) / 7.0f;
    float new_time    = (float)GetTime() + time_offset;
    // 7 and 0.5 are coprime in relation to each other, so the numbers
    // generated by dividing 0.5 by 7 will never line up cleanly with
    // steps of 0.5, thus the indicators will never be synchronized
    //                                         ^ mostly, as the chance for
    //                                           the remainders to not be
    //                                           equal is never zero

    player->indicator->pos = (Vector2){
        player->pos.x + PLAYER_HITBOX_W / 2 - player->indicator->tex.width / 2,
        //              ^ origin <- center of player hitbox
        //                                    ^ move back by indicator width
        player->pos.y - Lerp(50, 80, ping_pong(new_time, 0.5f))
    };

    DrawTextureV(player->indicator->tex, player->indicator->pos, player->indicator->tint);
}

void player_health_ring_draw(Player* player) {
    int health = player->health;
    
    SpriteAnimation* anim = &player->ring->anim;
    animation_set_frame(anim, health);
    Rectangle anim_frame_rec = anim->frame_rec;    
    DrawTextureRec(anim->tex, anim_frame_rec, player->ring->pos, WHITE);

    const char* to_print = TextFormat("%d", health);
    int font_size = 52 * ZOOM_FACTOR;
    int text_size = MeasureText(to_print, font_size);
    DrawText(to_print, player->ring->pos.x + TW_X(0.5) - text_size / 2, player->ring->pos.y + TW_Y(0.5) - font_size / 2, font_size, WHITE);
}

#define DECOR_COG_SPIN_SPEED_MIN -20 * 5
#define DECOR_COG_SPIN_SPEED_MAX 20 * 5

typedef struct {
    Texture2D tex;
    Vector2   pos;
    float     rot;
    int       speed;
} DecorCog;

void decor_cog_init(DecorCog* cog, Texture2D tex, Vector2 pos) {
    cog->tex = tex;
    cog->pos = pos;
    cog->rot = 0.0f;
    cog->speed = GetRandomValue(DECOR_COG_SPIN_SPEED_MIN, DECOR_COG_SPIN_SPEED_MAX);
}

void decor_cog_draw(DecorCog* cog, float dt) {
    cog->rot += cog->speed * dt;
    if (cog->rot >= 360.0f) cog->rot -= 360.0f;

    DrawTexturePro(
        cog->tex,
        (Rectangle){0, 0, cog->tex.width, cog->tex.height},
        (Rectangle){cog->pos.x, cog->pos.y, cog->tex.width, cog->tex.height},
        (Vector2){cog->tex.width / 2, cog->tex.height / 2},
        cog->rot,
        WHITE
    );
}

int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "/bin/game");

    Texture2D background_tex;
    enum backgrounds {
        SKETCH,
        SKETCH2,
        // NEW,
        BACKGROUNDS_COUNT
    };
    switch (GetRandomValue(0, BACKGROUNDS_COUNT - 1))
    {
        case SKETCH:
            background_tex = LoadTexture("assets/background_sketch.png");
            break;
        case SKETCH2:
            background_tex = LoadTexture("assets/background_sketch2.png");
            break;
        // case NEW:
        default:
            // background_tex = LoadTexture("assets/background_new.png");
            background_tex = LoadTexture("assets/background_sketch.png");
            break;
    }
    SetTextureFilter(background_tex, TEXTURE_FILTER_BILINEAR);

    SpriteGroundTilemap ground_tiles;
    ground_tilemap_init(&ground_tiles);

    PlayerHealthRing ring1, ring2;
    player_health_ring_init(&ring1, PLAYER_1_HEALTH_RING_POSITION, WHITE);
    player_health_ring_init(&ring2, PLAYER_2_HEALTH_RING_POSITION, RED);
    PlayerIndicator indicator1, indicator2;
    player_indicator_init(&indicator1, WHITE);
    player_indicator_init(&indicator2, RED);
    Player player1, player2;
    player_init(&player1, PLAYER_1_STARTING_POSITION, PLAYER_BASE_SPEED, PLAYER_CONTROLS_WASD, PLAYER_FACING_RIGHT, &indicator1, &ring1);
    player_init(&player2, PLAYER_2_STARTING_POSITION, PLAYER_BASE_SPEED, PLAYER_CONTROLS_ARWS, PLAYER_FACING_LEFT, &indicator2, &ring2);

    Scoreboard sb;
    scoreboard_init(&sb, (Vector2){FRAME_WIDTH / 2, 0});
    
    Camera2D camera = {0};
    camera.target   = (Vector2){0, 0};
    camera.offset   = (Vector2){0, 0};
    camera.rotation = 0.0f; 
    camera.zoom     = 1.0f / ZOOM_FACTOR;

    const size_t decor_cogs_size = 20;
    DecorCog decor_cogs_bottom[decor_cogs_size];
    DecorCog decor_cogs_top[decor_cogs_size];
    Rectangle bottom_decor_area = {FRAME_WIDTH / 4 + TW_X(0.5), FRAME_HEIGHT - 150, FRAME_WIDTH / 2 - TW_X(1), TW_Y(1)};
    Rectangle top_decor_area = {FRAME_WIDTH / 4 + TW_X(1.6), 0, FRAME_WIDTH / 4, TW_Y(1)};

    Texture2D decor_cog_small_tex = LoadTexture("assets/cog_small.png");
    Texture2D decor_cog_big_tex   = LoadTexture("assets/cog_big.png");
    SetTextureFilter(decor_cog_small_tex, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(decor_cog_big_tex, TEXTURE_FILTER_BILINEAR);

    unsigned int cog_type;
    Texture2D    cog_tex_used;
    for (size_t i = 0; i < decor_cogs_size; ++i)
    {
        Vector2 bottom_point = {
            (float)GetRandomValue((int)bottom_decor_area.x, (int)(bottom_decor_area.x + bottom_decor_area.width)),
            (float)GetRandomValue((int)bottom_decor_area.y, (int)(bottom_decor_area.y + bottom_decor_area.height))
        };
        cog_type = GetRandomValue(0, 1);
        cog_tex_used = cog_type ? decor_cog_small_tex : decor_cog_big_tex;
        decor_cog_init(&decor_cogs_bottom[i], cog_tex_used, bottom_point);

        cog_type = GetRandomValue(0, 1);
        cog_tex_used = cog_type ? decor_cog_small_tex : decor_cog_big_tex;
        Vector2 top_point = {
            (float)GetRandomValue((int)top_decor_area.x, (int)(top_decor_area.x + top_decor_area.width)),
            (float)GetRandomValue((int)top_decor_area.y, (int)(top_decor_area.y + top_decor_area.height))
        };
        decor_cog_init(&decor_cogs_top[i], cog_tex_used, top_point);
    }
    
    SetTargetFPS(GAME_FPS);
    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        // while moving the window, the game pauses, so dt can accumulate and produce weird behaviour
        if (dt > 0.25f) dt = 0.25f;
        
        player_process(&player1, dt);
        player_process(&player2, dt);
        players_process_collision_with_each_other(&player1, &player2, &sb);
        
        BeginDrawing();
        {
            ClearBackground(RAYWHITE);
            DrawTexturePro(
                background_tex,
                (Rectangle){0.0f, 0.0f, (float)background_tex.width, (float)background_tex.height},
                (Rectangle){0.0f, 0.0f, (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT},
                (Vector2){0.0f, 0.0f},
                0.0f,
                WHITE
            );
            
            BeginMode2D(camera);

            /*
#if _PIHNEA_DEBUG // draw minimal possible combinations of ground tiles
            ground_tilemap_draw_rec(ground_tiles, (Rectangle){0, 0, TW_X(1), TW_Y(1)});
            ground_tilemap_draw_rec(ground_tiles, (Rectangle){0, TW_Y(1), TW_X(3), TW_Y(1)});
            ground_tilemap_draw_rec(ground_tiles, (Rectangle){0, TW_Y(2), TW_X(1), TW_Y(3)});
            ground_tilemap_draw_rec(ground_tiles, (Rectangle){TW_X(1), TW_Y(2), TW_X(3), TW_Y(3)});
#endif
            */

            for(size_t i = 0; i < GLOBAL_LEVEL_SIZE; ++i) ground_tilemap_draw_rec(ground_tiles, GLOBAL_LEVEL[i]);

#if _PIHNEA_DEBUG // draw player hitboxes
            DrawRectangleLinesEx(player_hitbox(&player1), 2.0f, RED);
            DrawRectangleLinesEx(player_hitbox(&player2), 2.0f, RED);
#endif

            player_draw(&player1);
            player_draw(&player2);
            player_indicator_draw(&player1);
            player_indicator_draw(&player2);
            player_health_ring_draw(&player1);
            player_health_ring_draw(&player2);
            
            for (size_t i = 0; i < decor_cogs_size; ++i)
            {
                decor_cog_draw(&decor_cogs_bottom[i], dt);
                decor_cog_draw(&decor_cogs_top[i], dt);
            }
            scoreboard_draw(&sb);
            

            EndMode2D();
        }
        EndDrawing();
    }

    UnloadTexture(background_tex);
    UnloadTexture(ground_tiles.tex);
    for (int i = 0; i < PLAYER_STATE_COUNT; ++i)
    {
        UnloadTexture(player1.anims[i].tex);
        UnloadTexture(player2.anims[i].tex);
    }
    UnloadTexture(indicator1.tex);
    UnloadTexture(indicator2.tex);
    UnloadTexture(ring1.anim.tex);
    UnloadTexture(ring2.anim.tex);
    UnloadTexture(sb.tex);
    UnloadTexture(decor_cog_small_tex);
    UnloadTexture(decor_cog_big_tex);
    
    return 0;
}
