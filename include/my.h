/*
** EPITECH PROJECT, 2025
** my
** File description:
** Header file
*/

#include <SFML/Graphics.h>
#include <SFML/Audio.h>
#include <SFML/Window/Event.h>

#ifndef MY_
    #define MY_

typedef struct sprite_s {
    sfSprite *sprite;
    sfVector2f pos;
    sfIntRect rect;
    int pos_max;
    sfTexture *texture;
    sfClock *clock;
} sprite_t;

typedef struct player_s {
    int lifes;
    int max_kills;
    int act_kills;
} player_t;

typedef struct audio_s {
    sfSoundBuffer *buff_k;
    sfSoundBuffer *buff_l;
    sfMusic *music;
    sfSound *killing;
    sfSound *lose_life;
} audio_t;

typedef struct level_s {
    int level;
    sprite_t **tab;
    int nb_ennemies;
} level_t;

typedef struct world_s {
    sfRenderWindow *window;
    sprite_t *cursor;
    sprite_t *backround;
    sprite_t *top;
    sprite_t *bottom;
    player_t *player;
    audio_t *audio;
    level_t *level;
} world_t;

int my_put_nbr(int nb);
void my_puterror(char *str);
void my_putstr(char *str);
void my_putchar(char c);
int my_strlen(char const *str);
int my_intlen(int nb);
char *my_strcat(char *dest, char const *src);
char *my_revstr(char *str);

void analyse_events(world_t *world, sfEvent event,
    sprite_t **sprite, int nb_sprites);
void close_window(sfRenderWindow *window);

void print_sprite(world_t *world);
void move_rect(sprite_t *sprite_d);
void general_behaviour(world_t *world, sprite_t **sprite, int nb_sprites);
void update_cursor(world_t *world);

void print_score(world_t *world);
void print_text(world_t *world, char *str,
    unsigned int size, sfVector2f *pos);
char *int_to_str(int nb);

sfRenderWindow *initialize_window(int width, int height);
player_t *new_game_init_player(void);
world_t *init_world(sfRenderWindow *window);
sprite_t *backround_init(char *name);

void menu_replay(world_t *world);
sprite_t *initialize_demons(void);
sprite_t **create_tab_sprites(int nb_sprites);
level_t *init_level(int lvl);

void destroy_level(level_t *level);
void finish_programm(world_t *world);
void destroy_audio(audio_t *audio);

#endif /* MY_ */
