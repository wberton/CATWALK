// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>

#include "Assets.h"
#include "Player.h"
#include "Screen.h"

player* player_create() {
    player *new_player = (player *) malloc(sizeof(player));

    if (!new_player) {
        fprintf(stderr, "Erro ao criar novo player.\n");
        return NULL;
    }

    memset(new_player, 0, sizeof(player));

    new_player->sprites = load_player_sprites();

    if (!new_player->sprites) {
        fprintf(stderr, "Erro ao criar sprites do novo player.\n");
        return NULL;
    }

    new_player->HP_ind = load_hp_indicator();

    if (!new_player->HP_ind) {
        fprintf(stderr, "Erro ao criar indicador de HP do novo player.\n");
        return NULL;
    }

    new_player->control = joystick_create();

    if (!new_player->control) {
        fprintf(stderr, "Erro ao criar controle do novo player.\n");
        return NULL;
    }

    // Inicializando hitbox
    new_player->width = PLAYER_SIDE_X;
    new_player->height = PLAYER_SIDE_Y;
    
    // Posição inicial
    new_player->x = 40.0;
    new_player->y = GROUND;

    new_player->face = 1;
    new_player->frame_delay = 20;

    // Atributos iniciais do jogador
    new_player->health = 5;

    return new_player;
}

void player_control (int keycode, Joystick *joystick) {
    if (keycode == ALLEGRO_KEY_RIGHT) {
        joystick_right(joystick);
    }

    else if (keycode == ALLEGRO_KEY_LEFT) {
        joystick_left(joystick);
    }

    else if (keycode == ALLEGRO_KEY_UP) {
        joystick_up(joystick);
    }

    else if (keycode == ALLEGRO_KEY_DOWN) {
        joystick_down(joystick);
    }

    else if (keycode == ALLEGRO_KEY_SPACE) {
        joystick_jump(joystick);
    }

    else if (keycode == ALLEGRO_KEY_ENTER) {
        joystick_select(joystick);
    }
}

/* Função responsável pela movimentação do player no jogo. Recebe o player como parâmetro
e atualiza os valores da sua posição na estrutura com base no botão pressionado.
Também define se o player está virado para esquerda ou direita e se está no chão. */
void update_player_position (player *element) {
    // Reset da hitbox para o tamanho normal
    element->width = PLAYER_SIDE_X;
    element->height = PLAYER_SIDE_Y;

    // Movimentação para esquerda
    if (element->control->left) {
        element->face = 0; 
        if ((element->x - PLAYER_STEP) > (element->width / 2)) {
            element->x -= PLAYER_STEP;
        }
    }
    
    // Movimentação para direita
    if (element->control->right) {
        element->face = 1; 
        element->x += PLAYER_STEP;

        // Se tentar passar do limite, trava a posição no limite
        if (element->x >= LEVEL_LIMIT) {
            element->x = LEVEL_LIMIT;
        }
    }

    // Agachamento (duck)
    if (element->control->down) {
        element->height = PLAYER_SIDE_Y / 2;
    }

    // Pulo (precisa estar no chão)
    if (element->control->jump && element->on_ground) {
        element->yvel = -JUMP_FORCE;
        element->on_ground = 0;
    }

    // Gravidade sempre agindo no eixo Y
    element->yvel += GRAVITY;
    element->y += element->yvel;

    // Se estiver no chão
    if (element->y >= GROUND) {
        element->y = GROUND;
        element->yvel = 0;
        element->on_ground = 1;
    }
    else {
        element->on_ground = 0;
    }

    // Contador para animação
    element->frame_count++;

    if (element->frame_count >= element->frame_delay) {
        element->cur_frame++;
        element->frame_count = 0;    
    }
}

/* Função que checa se o player colidiu com o obstáculo. Calcula as bordas de ambos
o player e obstáculo, depois as compara pra ver se existe overlap, se existir, colidiu,
e retorna 1, se não, não colidiu e retorna 0. */
int check_collision (player *p, Obstacle *o) {
    // Calculando as bordas do player
    float p_min_x = p->x - (p->width / 2.0f);
    float p_max_x = p->x + (p->width / 2.0f);
    float p_min_y = p->y - (p->height / 2.0f);
    float p_max_y = p->y + (p->height / 2.0f);

    // Calculando as bordas do obstáculo
    float o_min_x = o->x - (o->width / 2.0f);
    float o_max_x = o->x + (o->width / 2.0f);
    float o_min_y = o->y - (o->height / 2.0f);
    float o_max_y = o->y + (o->height / 2.0f);

    // Se a colisão acontecer
    if ((p_max_x >= o_min_x) && (p_min_x <= o_max_x) && (p_max_y >= o_min_y) && (p_min_y <= o_max_y)) {
        return 1;
    }

    // Colisão não aconteceu
    return 0;
}

int health_check (player *element) {
    if (element->health == 0) {
        return 0;
    }
    else {
        return 1;
    }
}

void player_lvl_up (player *element) {
    if (!element) {
        return;
    }

    element->x = 40.0;
    element->y = GROUND;

    element->interact = 0;
    element->interact_timer = 0;

    if (element->health < 5) {
        element->health++;
    }

    if (element->cur_lvl == LEVEL_1) {
        element->cur_lvl = LEVEL_2;
    }
    else if (element->cur_lvl == LEVEL_2) {
        element->cur_lvl = LEVEL_3;
    }
    else if (element->cur_lvl == LEVEL_3) {
        element->cur_lvl = LEVEL_1;
        element->cur_state = GAME_COMPLETE;
    }
}

void destroy_player (player *element) {
    if (element) {
        free(element);
    }
}