/*
** EPITECH PROJECT, 2025
** initialize_all.c
** File description:
** All's in the name, we initialize
*/

#include "include/my.h"
#include <stdlib.h>
#include <time.h>

sprite_t *initialize_demons(void)
{
    sprite_t *demon = malloc(sizeof(sprite_t));
    sfClock *clock = sfClock_create();

    demon->rect = (sfIntRect) {0, 0, 80, 80};
    demon->texture = sfTexture_createFromFile("Assets/demons_spritesheet.png",
        NULL);
    demon->sprite = sfSprite_create();
    demon->pos_max = 1040;
    demon->pos.x = rand() %
        (800 - demon->rect.width);
    demon->pos.y = 600 * 2 / 3;
    demon->clock = clock;
    return demon;
}

static sprite_t *initialize_cursor(void)
{
    sprite_t *cursor = malloc(sizeof(sprite_t));
    sfClock *clock = sfClock_create();

    cursor->rect = (sfIntRect) {0, 0, 100, 100};
    cursor->texture = sfTexture_createFromFile("Assets/cursor_spritesheet.png",
        NULL);
    cursor->pos_max = 900;
    cursor->pos = (sfVector2f) {0, 0};
    cursor->sprite = sfSprite_create();
    cursor->clock = clock;
    sfSprite_setOrigin(cursor->sprite, (sfVector2f) {50, 50});
    sfSprite_setScale(cursor->sprite, (sfVector2f) {1.5, 1.5});
    return cursor;
}

player_t *new_game_init_player(void)
{
    player_t *player = malloc(sizeof(player_t));

    player->act_kills = 0;
    player->lifes = 5;
    return player;
}

sfRenderWindow *initialize_window(int width, int height)
{
    sfRenderWindow *window;
    sfVideoMode video_mode = {width, height, 32};

    window = sfRenderWindow_create(video_mode,
        "The Celestial hunter", sfDefaultStyle, 0);
    sfRenderWindow_setFramerateLimit(window, 120);
    sfRenderWindow_setMouseCursorVisible(window, sfFalse);
    return window;
}

sprite_t *backround_init(char *name)
{
    sprite_t *back = malloc(sizeof(sprite_t));

    back->pos = (sfVector2f) {-100, 0};
    back->texture = sfTexture_createFromFile(name, NULL);
    back->sprite = sfSprite_create();
    sfSprite_setTexture(back->sprite, back->texture, sfFalse);
    back->clock = NULL;
    return back;
}

static sfSound *create_sound(char *filename, float volume, sfSoundBuffer **buff)
{
    sfSound *sound = sfSound_create();

    *buff = sfSoundBuffer_createFromFile(filename);
    sfSound_setBuffer(sound, *buff);
    sfSound_setVolume(sound, volume);
    return sound;
}

static sfMusic *init_music(char *filename, float volume)
{
    sfMusic *music = sfMusic_createFromFile(filename);

    sfMusic_setLoop(music, sfTrue);
    sfMusic_setVolume(music, volume);
    return music;
}

static audio_t *init_audio(void)
{
    audio_t *audio = malloc(sizeof(audio_t));
    sfSound *lifes = create_sound("Audio/lose_heart.mp3", 100, &audio->buff_l);
    sfSound *killing = create_sound("Audio/explosion1.mp3", 80, &audio->buff_k);
    sfMusic *music = init_music("Audio/celestial_m1.mp3", 40);

    audio->music = music;
    audio->lose_life = lifes;
    audio->killing = killing;
    return audio;
}

world_t *init_world(sfRenderWindow *window)
{
    world_t *world = malloc(sizeof(world_t));
    sprite_t *cursor = initialize_cursor();
    sprite_t *back = backround_init("Assets/back_moutain.png");
    sprite_t *bottom = backround_init("Assets/back_waves.png");
    sprite_t *top = backround_init("Assets/back_clouds.png");
    player_t *player = new_game_init_player();
    audio_t *audio = init_audio();

    world->window = window;
    world->cursor = cursor;
    world->backround = back;
    world->top = top;
    world->bottom = bottom;
    world->player = player;
    world->audio = audio;
    return world;
}
