// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Assets.h"
#include "Screen.h"
#include "Obstacles.h"

/* Função responsável por criar a lista de obstáculos. Aloca e retorna o primeiro
nó que serve como início da lista. */
Obstacle* create_obstacles_list () {
    // Alocando memória para estrutura
    Obstacle *element = (Obstacle *) malloc(sizeof(Obstacle));

    if (!element) {
        fprintf(stderr, "Erro na alocação da lista de obstáculos.\n");
        return NULL;
    }

    // Inicializando a memória
    memset(element, 0, sizeof(Obstacle));

    return element;
}

/* Função responsável por adicionar um novo obstáculo na lista. Recebe o primeiro
obstáculo, o tipo e posição do obstáculo novo, e a estrutura com todas as sprites.
Preenche os campos com base no tipo do obstáculo novo. */
void add_obstacle (Obstacle *element, Obstacle_sprites *sprites, int type, float x, float y) {
    if (!element || !sprites) {
        return;
    }

    // Alocando memória para estrutura
    Obstacle *new_obstacle = (Obstacle *) malloc(sizeof(Obstacle));

    if (!new_obstacle) {
        fprintf(stderr, "Erro de alocação ao adicionar obstáculo.\n");
        return;
    }
    
    // Inicializando a memória
    memset(new_obstacle, 0, sizeof(Obstacle));

    // Preenchendo as características do obstáculo
    new_obstacle->type = type;
    new_obstacle->x = x;
    new_obstacle->y = y;
    new_obstacle->sprite = sprites->sprite[new_obstacle->type];
    new_obstacle->width = al_get_bitmap_width(sprites->sprite[new_obstacle->type]);
    new_obstacle->height = al_get_bitmap_height(sprites->sprite[new_obstacle->type]);

    // Obstáculos que se movem
    if (new_obstacle->type == OLDLADY) {
        new_obstacle->speed = 1.0f + ((float)rand() / (float)RAND_MAX) * 1.5f;
        new_obstacle->direction = 1;
    }
    else if (new_obstacle->type == PASSINGCAR) {
        new_obstacle->speed = 6.0f + (((float)rand() / (float)RAND_MAX) * 1.5f);
        new_obstacle->direction = 1;
    }

    // Adicionando o obstáculo no final da fila
    Obstacle *aux = element;

    while (aux->next) {
        aux = aux->next;
    }

    aux->next = new_obstacle;
}

/* Função responsável por atualizar a posição dos obstáculos que se mexem
durante a fase. Faz a verificação se a velocidade do objeto não é nula (se move)
e então atualiza sua posição conforme a direção. Caso o objeto ultrapasse uma posição
fora dos limites, muda o sentido. */
void update_obstacles (Obstacle *element) {
    if (!element) {
        return;
    }

    Obstacle *aux = element->next;

    while (aux) {
        // Se o obstáculo se mover
        if (aux->speed > 0) {
            // Movimentação para direita
            if (aux->direction == 0) {
                aux->x += aux->speed;

                if (aux->x > 5000) {
                    aux->direction ^= 1;
                }
            }
            // Movimentação para esquerda
            else if (aux->direction == 1) {
                aux->x -= aux->speed;

                if (aux->x < -50) {
                    aux->direction ^= 1;
                }
            }
        }
        aux = aux->next;
    }
}

/* Função responsável por desenhar os obstáculos na tela considerando a câmera.
Recebe a lista de obstáculos e a posição da câmera como parâmetro; */
void draw_obstacles (Obstacle *element, float camera_x) {
    if (!element) { return; }

    Obstacle *aux = element->next;

    while (aux) {
        // Cálculo da posição em relação a câmera
        float x_pos = aux->x - camera_x - (aux->width / 2.0f);
        float y_pos = aux->y - (aux->height / 2.0f);

        if (aux->sprite) {
            int flag = 0;

            if (aux->speed > 0 && aux->direction == 0) {
                flag = ALLEGRO_FLIP_HORIZONTAL;
            }

            al_draw_bitmap(aux->sprite, x_pos, y_pos, flag);
        }

        aux = aux->next;
    }
}

/* Retorna o ponteiro do obstáculo colidido, ou NULL se não houve colisão */
Obstacle* get_collision_obstacle (Obstacle *obs, player *element) {
    if (!element || !obs) {
        return NULL;
    }

    Obstacle *aux = obs->next;

    while (aux) {
        if (check_collision(element, aux)) {
            return aux;
        }
        aux = aux->next;
    }

    return NULL;
}

/* Função que retorna um ponteiro da lista de obstáculos da fase atual do player */
Obstacle *get_cur_lvl_obstacles (Catwalk_obstacles *obs, player *element) {
    if (element->cur_lvl == LEVEL_1) {
        return obs->obstacles[LEVEL_1];
    }
    else if (element->cur_lvl == LEVEL_2) {
        return obs->obstacles[LEVEL_2];
    }
    else if (element->cur_lvl == LEVEL_3) {
        return obs->obstacles[LEVEL_3];
    }
    
    return NULL;
}

/* Função que inicializa a lista de obstáculos de todas as fases. */
Catwalk_obstacles *init_obstacles () {
    Catwalk_obstacles *new_obstacles = (Catwalk_obstacles *) malloc(sizeof(Catwalk_obstacles));

    if (!new_obstacles) {
        fprintf(stderr, "Erro ao alocar memória para os obstáculos.\n");
        return NULL;
    }

    new_obstacles->sprites = load_obstacle_sprites();

    if (!new_obstacles->sprites) {
        free(new_obstacles);
        fprintf(stderr, "Erro ao carregar as sprites dos obstáculos.\n");
        return NULL;
    }

    new_obstacles->size = TOTAL_LEVELS;
    new_obstacles->obstacles = (Obstacle **) malloc(TOTAL_LEVELS * sizeof(Obstacle *));

    if (!new_obstacles->obstacles) {
        free(new_obstacles);
        fprintf(stderr, "Erro ao alocar vetor de fases\n");
        return NULL;
    }

    for (int i = 0; i < TOTAL_LEVELS; i++) {
        new_obstacles->obstacles[i] = create_obstacles_list();
        if (!new_obstacles->obstacles[i]) {
            return NULL;
        }
    }

    lv1_obstacles(new_obstacles->obstacles[LEVEL_1], new_obstacles->sprites);
    lv2_obstacles(new_obstacles->obstacles[LEVEL_2], new_obstacles->sprites);
    lv3_obstacles(new_obstacles->obstacles[LEVEL_3], new_obstacles->sprites);

    return new_obstacles;
}

/* Função que insere os obstáculos na fase 1. */
void lv1_obstacles(Obstacle *element, Obstacle_sprites *sprites) {
    if (!element || !sprites) {
        return;
    }

    add_obstacle(element, sprites, BROKENGLASS, 600, 470);
    add_obstacle(element, sprites, TRASHCAN, 1050, 450);
    add_obstacle(element, sprites, TRASHCAN, 1640, 450);
    add_obstacle(element, sprites, TRASHCAN, 1720, 450);
    add_obstacle(element, sprites, BROKENGLASS, 2050, 470);
    add_obstacle(element, sprites, TRASHCAN, 2350, 450);
    add_obstacle(element, sprites, BROKENGLASS, 2430, 470);
    add_obstacle(element, sprites, BROKENGLASS, 3000, 470);
    add_obstacle(element, sprites, MANHOLE, 3300, 500);
    add_obstacle(element, sprites, BROKENGLASS, 3600, 470);
    add_obstacle(element, sprites, TRASHCAN, 4000, 450);
    add_obstacle(element, sprites, TRASHCAN, 4500, 450);
    add_obstacle(element, sprites, OLDLADY, 4900, 440);
    add_obstacle(element, sprites, SCRATCHER, 4900, 340);
}

/* Função que insere os obstáculos na fase 2. */
void lv2_obstacles(Obstacle *element, Obstacle_sprites *sprites) {
    if (!element || !sprites) {
        return;
    }

    add_obstacle(element, sprites, HYDRANT, 400, 450);
    add_obstacle(element, sprites, HYDRANT, 900, 450);
    add_obstacle(element, sprites, TRASHCAN, 1480, 450);
    add_obstacle(element, sprites, HYDRANT, 1580, 450);
    add_obstacle(element, sprites, HYDRANT, 1800, 450);
    add_obstacle(element, sprites, OLDLADY, 3500, 450);
    add_obstacle(element, sprites, OLDLADY, 4000, 450);
    add_obstacle(element, sprites, OLDLADY, 4500, 450);
    add_obstacle(element, sprites, OLDLADY, 5000, 450);
    add_obstacle(element, sprites, MANHOLE, 3000, 500);
    add_obstacle(element, sprites, HYDRANT, 3580, 450);
    add_obstacle(element, sprites, BROKENGLASS, 4380, 470);
    add_obstacle(element, sprites, BROKENGLASS, 4590, 470);
    add_obstacle(element, sprites, SCRATCHER, 4900, 340);
}

/* Função que insere os obstáculos na fase 3. */
void lv3_obstacles(Obstacle *element, Obstacle_sprites *sprites) {
    if (!element || !sprites) {
        return;
    }

    add_obstacle(element, sprites, MANHOLE, 500, 500);
    add_obstacle(element, sprites, MANHOLE, 1500, 500);
    add_obstacle(element, sprites, MANHOLE, 2000, 500);
    add_obstacle(element, sprites, MANHOLE, 3000, 500);
    add_obstacle(element, sprites, HYDRANT, 3100, 450);
    add_obstacle(element, sprites, MANHOLE, 3500, 500);
    add_obstacle(element, sprites, MANHOLE, 4000, 500);
    add_obstacle(element, sprites, BROKENGLASS, 4420, 470);
    add_obstacle(element, sprites, MANHOLE, 4500, 500);
    add_obstacle(element, sprites, PASSINGCAR, 1000, 460);
    add_obstacle(element, sprites, PASSINGCAR, 3000, 460);
    add_obstacle(element, sprites, PASSINGCAR, 5000, 460);
    add_obstacle(element, sprites, PASSINGCAR, 7000, 460);
    add_obstacle(element, sprites, PASSINGCAR, 9000, 460);
    add_obstacle(element, sprites, PASSINGCAR, 11000, 460);
    add_obstacle(element, sprites, SCRATCHER, 4900, 340);
}

/* Função responsável por destruir a lista de obstáculos e liberar a memória alocada. */
void destroy_obstacle_list (Obstacle *element) {
    if (!element) {
        return;
    }

    Obstacle *aux_1 = element;
    Obstacle *aux_2 = NULL;

    while (aux_1) {
        aux_2 = aux_1->next;
        free(aux_1);
        aux_1 = aux_2;
    }
}

void destroy_catwalk_obstacles (Catwalk_obstacles *element) {
    if (!element) {
        return;
    }

    if (element->obstacles) {
        free(element->obstacles);
    }

    free(element);
}