// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#ifndef __PLAYER__
#define __PLAYER__

#include <allegro5/allegro.h>

#include "Joystick.h"

#define PLAYER_STEP 8
#define PLAYER_SIDE_X 60
#define PLAYER_SIDE_Y 80

#define GRAVITY 1.0f
#define JUMP_FORCE 22.5f
#define GROUND 450.0f

struct Obstacle;

// Estruturas das sprites do indicador de HP
enum HP_indicator_sprites_index {
    HP_0 = 0,
    HP_1 = 1,
    HP_2 = 2,
    HP_3 = 3,
    HP_4 = 4,
    HP_5 = 5,
    HP_TOTAL = 6,
};

typedef struct {
    unsigned int size;
    ALLEGRO_BITMAP *hp_ind[];
} HP_indicator_sprites;

// Estruturas das sprites do player
enum Player_sprites_index {
    IDLE_0 = 0,
    IDLE_1 = 1,
    DUCK_0 = 2,
    DUCK_1 = 3,
    JUMP_0 = 4,
    JUMP_1 = 5,
    JUMP_2 = 6,
    JUMP_3 = 7,
    JUMP_4 = 8,
    MOVE_0 = 9,
    MOVE_1 = 10,
    INTER_0 = 11,
    INTER_1 = 12,
    P_SPRITES_TOTAL = 13,
};

typedef struct {
    unsigned int size;
    ALLEGRO_BITMAP *sprite[];
} Player_sprites;

// Definição da estrutura de um player
typedef struct {
    Player_sprites *sprites;         // Sprites do player
    Joystick *control;               // Controle

    // Controle de animação
    unsigned int cur_frame;
    unsigned int frame_count;        // Contador da animação
    unsigned int frame_delay;        // Velocidade da troca
    unsigned int face;               // 1 = direita, 0 = esquerda

    unsigned int width;              // Largura da hitbox
    unsigned int height;             // Altura da hitbox
    float x;                         // Coordenada x do meio
    float y;                         // Coordenada y do meio
    
    float yvel;                      // Velocidade vertical
    unsigned int on_ground;          // Flag se está ou não no chão

    unsigned int interact_timer;     // Contador de interação
    unsigned int interact;           // Flag se está ou não interagindo

    unsigned int cur_state;          // Tela que o jogador está
    unsigned int cur_lvl;            // Fase atual
    unsigned int health;             // HP
    HP_indicator_sprites *HP_ind;    // Indicador de HP

    unsigned int score;              // Pontuação
} player;

player* player_create ();
void player_control (int keycode, Joystick *joystick);
void update_player_position (player *element);
int check_collision (player *p, struct Obstacle *o);
int health_check (player *element);
void player_lvl_up (player *element);
void destroy_player (player *element);

#endif