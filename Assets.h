// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#ifndef __ASSETS__
#define __ASSETS__

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

#include "Player.h"
#include "Obstacles.h"

// Estruturas das imagens de fundo do jogo
enum Backgrounds_index {
    DEBUG_BG = 0,
    MAIN_MENU_BG = 1,
    GAME_OVER_BG = 2,
    GAME_COMPLETE_BG = 3,
    LEVEL_1_BG = 4,
    LEVEL_2_BG = 5,
    LEVEL_3_BG = 6,
    BG_TOTAL = 7,
};

// Estruturas das fontes ttf usadas no jogo
typedef struct {
    unsigned int size;
    ALLEGRO_BITMAP *bg[];
} Backgrounds;

enum Fonts_index {
    FONT_BIG = 0,
    FONT_MEDIUM = 1,
    FONT_SMALL = 2,
    FONT_TOTAL = 3,
};

typedef struct {
    unsigned int size;
    ALLEGRO_FONT *font[];
} Fonts;

// Funções de carregamento de arquivos
HP_indicator_sprites *load_hp_indicator ();
Player_sprites *load_player_sprites ();
Obstacle_sprites *load_obstacle_sprites ();
Backgrounds *load_backgrounds ();
Fonts *load_fonts ();
// Funções de limpeza de memória
void destroy_hp_indicator (HP_indicator_sprites *element);
void destroy_player_sprites (Player_sprites *element);
void destroy_obstacle_sprites (Obstacle_sprites *element);
void destroy_backgrounds (Backgrounds *element);
void destroy_fonts (Fonts *element);

#endif