/*
** EPITECH PROJECT, 2025
** end_menu.c
** File description:
** It's the pause / end menu
*/

#include "include/my.h"
#include <stdlib.h>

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

sprite_t **create_tab_sprites(int nb_sprites)
{
    sprite_t **tab = malloc(sizeof(sprite_t *) * nb_sprites);

    for (int i = 0; i < nb_sprites; i++){
        tab[i] = initialize_demons();
        sfSprite_setPosition(tab[i]->sprite, tab[i]->pos);
    }
    return tab;
}

level_t *init_level(int lvl)
{
    level_t *level = malloc(sizeof(level_t));

    level->level = lvl;
    level->nb_ennemies = 2;
    if (lvl == 2)
        level->nb_ennemies = 4;
    if (lvl == 3)
        level->nb_ennemies = 7;
    level->tab = create_tab_sprites(level->nb_ennemies);
    return level;
}

int verif_click(world_t world, sfEvent event)
{
    sfVector2i mouse_pos = {0, 0};

    if (event.type == sfEvtMouseButtonPressed){
        mouse_pos = (sfVector2i) {event.mouseButton.x, event.mouseButton.y};
    }
}

int menu_replay(world_t *world)
{
    sprite_t *blurred_back = backround_init("Assets/back_blured.png");
    sfVector2f pos = {50, 20};
    int lvl = 0;

    while (sfRenderWindow_isOpen(world->window)){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window, blurred_back->sprite, NULL);
        print_text(world, "YOU LOST", 150, &pos);
        update_cursor(world);
        general_behaviour(world, NULL, 0);
        sfRenderWindow_display(world->window);
    }
    return lvl;
}
