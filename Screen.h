// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#ifndef __SCREEN__
#define __SCREEN__

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

#define X_SCREEN 800
#define Y_SCREEN 600
#define LEVEL_LIMIT 5000.0f

#define FONT_BIG_SIZE 98
#define FONT_MEDIUM_SIZE 76
#define FONT_SMALL_SIZE 54

enum Player_cur_state {
    MAIN_MENU = 0,
    GAME_START = 1,
    GAME_OVER = 2,
    GAME_COMPLETE = 3,
    QUIT = 4,
    DEBUG = 5,
};

enum Player_cur_level {
    LEVEL_1      = 0,
    LEVEL_2      = 1,
    LEVEL_3      = 2,
    TOTAL_LEVELS = 3,
};

void debug_catch_control (Joystick *control, int *flag);
void debug_level (Fonts *fonts, Backgrounds *background, player *element);
ALLEGRO_BITMAP *get_player_sprite (player *element);
float calculate_camera (player *element);
void draw_scrolling_background (ALLEGRO_BITMAP *background, float camera_x);
void draw_player_relative (player *element, float camera_x);
void menu_nav (player *element, int *hover);
void catwalk_main_menu (Fonts *fonts, Backgrounds *backgrounds, int hover);
void catwalk_hud (Fonts *fonts, player *element);
void catwalk_level_1 (Fonts *fonts, Backgrounds *background, player *element, Obstacle *obstacles);
void catwalk_level_2 (Fonts *fonts, Backgrounds *background, player *element, Obstacle *obstacles);
void catwalk_level_3 (Fonts *fonts, Backgrounds *background, player *element, Obstacle *obstacles);
void catwalk_game_over (Backgrounds *backgrouds, Fonts *fonts, player *element, int hover);
void catwalk_end (Backgrounds *backgrouds, Fonts *fonts, player *element, int hover);







#endif