/*
** EPITECH PROJECT, 2025
** my
** File description:
** my
*/

#include <SFML/Graphics.h>
#include <SFML/System.h>
#include <SFML/Window.h>
#include <SFML/Audio.h>
#include <fcntl.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#ifndef _MY_
    #define _MY_
    #define NB_BUTTONS 5
    #define NB_MAPS 3
    #define SPEED_PLAYER 1
    #define TILE_SIZE 32
    #define ROTATE_ANGLE 0.001f
    #define PLAYER_SPEED 0.05f
    #define N_RAYS 60
    #define RAY_LENGTH 200
    #define MAX_AMMO 2
    #define FRAME_W 108
    #define FRAME_H 106
    #define GUN_SCALE 1.7f
    #define FRAME_MS 80
    #define FIRE_FRAMES 4
    #define RELOAD_FRAMES 10
    #define PARTICLES 30

typedef enum {
    GUN_IDLE = 0,
    GUN_FIRING,
    GUN_EMPTY,
    GUN_RELOADING,
} gun_state_t;

typedef struct gun_s {
    sfTexture *sheet;
    sfSprite *sprite;
    sfClock *clock;
    gun_state_t state;
    int ammo;
    int frame;
} gun_t;

typedef struct button_s {
    sfTexture **textures;
    sfSprite *sprite;
    int selected;
    int(*function)(void *);
} button_t;

typedef struct menu_params_s {
    button_t **buttons;
    sfRectangleShape *rect;
    int *menu;
} menu_params_t;

typedef struct player_s {
    float x;
    float y;
    float angle;
    float fov;
    int health;
} player_t;

typedef struct tile_pos_s {
    int i;
    int j;
} tile_pos_t;

typedef struct barrel_s {
    float x;
    float y;
    int active;
} barrel_t;

typedef struct map_s {
    char **map;
    int width;
    int height;
    barrel_t barrels[32];
    int nb_barrels;
} map_t;

typedef struct ray_s {
    float angle;
    float ray_length;
    map_t *map;
} ray_t;

typedef struct hit_s {
    sfVector2f point;
    int is_vertical;
} hit_t;

typedef struct textures_s {
    sfTexture *wall;
    sfTexture *floor;
} textures_t;

typedef struct options_s {
    int show_map;
    int play_sound;
    int volume;
    int brightness;
    int sensitivity;
    int flashlight;
} options_t;

typedef struct particle_s {
    float y;
    float x;
    float vy;
    float vx;
    float lifetime;
    float elapsed;
    int actived;
} particle_t;

typedef struct particles_sys_s {
    sfClock *clock;
    particle_t particles[PARTICLES];
} particles_sys_t;

typedef struct game_s {
    sfRenderWindow *window;
    int fullscreen;
    int map_id;
    map_t map;
    player_t player;
    gun_t gun;
    textures_t textures;
    options_t options;
    sfMusic *music[2];
    particles_sys_t particles;
    sfSoundBuffer *sound_buffers[2];
    sfSound *sounds[2];
} game_t;

typedef struct s_ray_step {
    float fx;
    float fy;
    float sx;
    float sy;
} ray_step_t;

typedef struct wall_col_s {
    int x;
    float top;
    float bottom;
    float tex_x;
    float tex_h;
    int is_vertical;
    sfColor light_color;
} wall_col_t;

typedef struct frame_s {
    sfIntRect rect;
    sfVector2f origin;
} frame_t;

typedef struct floor_ctx_s {
    float lx;
    float ly;
    float rx;
    float ry;
    float px;
    float py;
    sfVector2u tsz;
    sfVector2u sz;
} floor_ctx_t;

typedef struct save_s {
    int map_id;
    float player_x;
    float player_y;
    float player_angle;
    int ammo;
    int flashlight;
} save_t;

int main_menu(game_t *game);
int play(void *menu);
int quit(void *window);
int logo_func(void *param);
int credits(void *param);
int options(void *pointer);
int choose_map(void *map);
int pause_menu(game_t *game);
int is_hovering(sfRenderWindow *window, button_t *button);
int manage_mouse_click(game_t *game, int *menu, button_t **buttons);
int analyse_menu_events(game_t *game, int *menu, button_t **buttons);
void update_music(game_t *game, int music_id);
void position_main_menu_buttons(sfRenderWindow *window, button_t **buttons);
void scale_buttons(button_t **buttons, float x, float y);
void color_button(button_t *button);
void draw_buttons(sfRenderWindow *window, button_t **buttons, int nb_buttons);
button_t **create_main_buttons(void);
void button_destroy(button_t *button);
int toggle_fullscreen(sfRenderWindow **window, int *fullscreen);
int manage_keyboard(game_t *game, sfEvent *evt);
int map_selection_screen(game_t *game);
void destroy_buttons(button_t **buttons, int nb);
void select_buttons(button_t **buttons, sfEvent *event);
int options_menu(game_t *game, button_t **buttons);
int render_background(game_t *game, char *path);
int sound_toggle(void *menu);
int shoot(game_t *game);
int reload(game_t *game);
int show_map(void *game);
int slide_events(sfRenderWindow *window, sfEvent *event);
void slide(game_t *game, button_t **buttons, sfRectangleShape *rect);
void draw_birghtness_slider(game_t *game, sfRectangleShape *rect);
void draw_sensitivity_slider(game_t *game, sfRectangleShape *rect);
void draw_volume_slider(game_t *game, sfRectangleShape *rect);
int options_menu_display(game_t *game, button_t **buttons,
    sfRectangleShape *rect);
button_t *create_button(char *texture,
    char *selected,
    char *clicked,
    int(*function)(void *));
int manage_keyboard_menu(game_t *game,
    button_t **buttons,
    sfEvent *evt,
    int *menu);

int run_game(game_t *game);
int load_map(map_t *map, player_t *player, const char *path);
int draw_map(sfRenderWindow *window, map_t *map);
void shoot_barrels(game_t *game);
void draw_barrels(sfRenderWindow *window, game_t *game);
int draw_player(sfRenderWindow *window, player_t *player);
void update_player(game_t *game);
void draw_rays(sfRenderWindow *window, player_t *player, map_t *map);
sfVector2f raycast(player_t *player, float angle, map_t *map);
hit_t raycast_ext(player_t *player, float angle, map_t *map);
void draw_3d_view(sfRenderWindow *window, game_t *game);
sfSprite *create_sprite(const char *path, sfTexture **out_texture);
void save_game(game_t *game);
int load_save(game_t *game);
int load_save_btn(void *param);

int gun_init(gun_t *gun);
void gun_free(gun_t *gun);
void gun_fire(gun_t *gun, game_t *game);
void gun_reload(gun_t *gun, game_t *game);
void gun_update(gun_t *gun);
void draw_gun(sfRenderWindow *window, gun_t *gun);

void init_particles(particles_sys_t *ps);
void spawn_particles(particles_sys_t *ps, sfVector2f *pos, gun_t *gun);
void update_particles(particles_sys_t *ps);
void free_particles(particles_sys_t *ps);
void draw_particles(sfRenderWindow *window, particles_sys_t *ps);

int init_textures(game_t *game);
void free_textures(game_t *game);
void draw_textured_walls(sfRenderWindow *window, game_t *game);
void draw_floor_ceiling(sfRenderWindow *window, game_t *game);
sfColor compute_light(game_t *game, float dist, unsigned int i,
    int is_vertical);
int analyse_map_selection_events(game_t *game, int *menu,
    button_t **buttons, button_t *save_btn);

void draw_hud(sfRenderWindow *window, game_t *game);
void set_resolution(game_t *game, unsigned int w, unsigned int h);
void draw_resolution_presets(game_t *game, sfText *text,
    sfRectangleShape *rect);
int click_resolution(game_t *game);
void set_resolution(game_t *game, unsigned int w, unsigned int h);
int draw_sliders_and_res(game_t *game, sfRectangleShape *rect);
void draw_map_switch(game_t *game, sfRectangleShape *rect, int value);
void draw_sound_switch(game_t *game, sfRectangleShape *rect, int value);
#endif // _MY_
