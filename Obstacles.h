// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#ifndef __OBSTACLES__
#define __OBSTACLES__

#include <allegro5/allegro.h>

// Estruturas dos obstáculos
enum Obstacles_index {
    HYDRANT = 0,
    TRASHCAN = 1,
    BROKENGLASS = 2,
    MANHOLE = 3,
    OLDLADY = 4,
    PASSINGCAR = 5,
    SCRATCHER = 6,
    O_SPRITES_TOTAL = 7,
};

typedef struct {
    unsigned int size;
    ALLEGRO_BITMAP *sprite[];
} Obstacle_sprites;

typedef struct Obstacle {
    int type;
    ALLEGRO_BITMAP *sprite;

    unsigned int width;             // Largura da hitbox
    unsigned int height;            // Altura da hitbox
    float x;                        // Coordenada x do meio
    float y;                        // Coordenada y do meio
    
    float speed;        
    unsigned int direction;
    
    struct Obstacle *next;
} Obstacle;

typedef struct {
    unsigned int size;
    Obstacle **obstacles;
    Obstacle_sprites *sprites;
} Catwalk_obstacles;

// Funções de criação dos obstáculos
Obstacle* create_obstacles_list ();
void add_obstacle (Obstacle *element, Obstacle_sprites *sprites, int type, float x, float y);
// Função de obstáculos móveis
void update_obstacles (Obstacle *element);
// Função de desenho dos obstáculos em tela
void draw_obstacles (Obstacle *element, float camera_x);
// Funções de colisão do player com os obstáculos
Obstacle* get_collision_obstacle (Obstacle *obs, player *element);
Obstacle *get_cur_lvl_obstacles (Catwalk_obstacles *obs, player *element);
// Funções que colocam os obstáculos nas fases
Catwalk_obstacles *init_obstacles ();
void lv1_obstacles (Obstacle *element, Obstacle_sprites *sprites);
void lv2_obstacles (Obstacle *element, Obstacle_sprites *sprites);
void lv3_obstacles (Obstacle *element, Obstacle_sprites *sprites);
// Função de limpeza de memória
void destroy_obstacle_list (Obstacle *element);
void destroy_catwalk_obstacles (Catwalk_obstacles *element);

#endif