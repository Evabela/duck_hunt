/*
** EPITECH PROJECT, 2025
** initialize_all.c
** File description:
** All's in the name, we initialize
*/

#include "include/my.h"
#include <stdlib.h>
#include <time.h>

sprite_t *initialize_demons(sfRenderWindow *window)
{
    sprite_t *demon = malloc(sizeof(sprite_t));

    demon->rect = (sfIntRect) {0, 0, 80, 80};
    demon->texture = sfTexture_createFromFile("Assets/demons_spritesheet.png", NULL);
    demon->sprite = sfSprite_create();
    demon->pos_max = 1040;
    demon->pos.x = rand() %
        (800 - demon->rect.width);
    demon->pos.y = 600 * 2 / 3;
    return demon;
}

sprite_t *initialize_cursor(void)
{
    sprite_t *cursor = malloc(sizeof(sprite_t));

    cursor->rect = (sfIntRect) {0, 0, 100, 100};
    cursor->texture = sfTexture_createFromFile("Assets/cursor_spritesheet.png", NULL);
    cursor->pos_max = 900;
    cursor->pos = (sfVector2f) {0, 0};
    cursor->sprite = sfSprite_create();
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

void destroy_sprite(sprite_t **sprite)
{
    sfSprite_destroy((*sprite)->sprite);
    sfTexture_destroy((*sprite)->texture);
    free(*sprite);
    *sprite = NULL;
}
