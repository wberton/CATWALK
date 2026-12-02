// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>

#include "Assets.h"
#include "Player.h"
#include "Screen.h"

/* Essa função recebe o controle do player e um ponteiro para um inteiro.
Devolve nesse ponteiro, com base no controle, uma flag específica.
- 1 se o botão é para baixo
- 2 se o botão é pulo
- 3 se o botão é para esquerda
- 4 se o botão é para direita
- 5 se o botão é para cima
- 6 se o botão é select
- 0 se nenhum botão está sendo apertado */
void debug_catch_control (Joystick *control, int *flag) {
    if (control->down) {
        *flag = 1;
    }
    else if (control->jump) {
        *flag = 2;
    }
    else if (control->left) {
        *flag = 3;
    }
    else if (control->right) {
        *flag = 4;
    }
    else if (control->up) {
        *flag = 5;
    }
    else if (control->select) {
        *flag = 6;
    }
    else {
        *flag = 0;
    }
}

/* Essa é uma fase de debug. Mostra em tela a posição do player, o botão que
está sendo apertado, o fundo e algumas informações sobre as fontes carregadas. */
void debug_level (Fonts *fonts, Backgrounds *background, player *element) {
    al_clear_to_color(al_map_rgb(0, 0, 0));

    // Pegando qual botão está sendo apertado
    int flag;
    debug_catch_control(element->control, &flag);

    // Calculando posição da câmera
    float camera_x = calculate_camera(element);
    draw_scrolling_background(background->bg[DEBUG_BG], camera_x);

    // Desenhando o player na tela
    draw_player_relative(element, camera_x);

    // Desenhando o HUD na tela
    catwalk_hud(fonts, element);

    // Mostrando as opções de fontes do jogo
    al_draw_text(fonts->font[FONT_BIG], al_map_rgb(255, 255, 255), X_SCREEN, (Y_SCREEN - FONT_BIG_SIZE) , ALLEGRO_ALIGN_RIGHT, "BIG");
    al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), (X_SCREEN / 2), (Y_SCREEN - FONT_MEDIUM_SIZE) , ALLEGRO_ALIGN_CENTER, "MEDIUM");
    al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(255, 255, 255), 10, (Y_SCREEN - FONT_SMALL_SIZE), ALLEGRO_ALIGN_LEFT, "SMALL");

    // Escrevendo em tela a posição do player
    al_draw_textf(fonts->font[FONT_SMALL], al_map_rgb(255, 0, 0), (X_SCREEN / 2), 0, ALLEGRO_ALIGN_CENTER, "YVEL: %.1f", element->yvel);
    al_draw_textf(fonts->font[FONT_SMALL], al_map_rgb(0, 255, 0), (X_SCREEN / 2), FONT_SMALL_SIZE, ALLEGRO_ALIGN_CENTER, "X: %.1f", element->x);
    al_draw_textf(fonts->font[FONT_SMALL], al_map_rgb(0, 0, 255), (X_SCREEN / 2), FONT_SMALL_SIZE * 2, ALLEGRO_ALIGN_CENTER, "Y: %.1f", element->y);

    // Escrevendo em tela o botão apertado pelo player
    if (flag == 1) {
        al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), X_SCREEN/2, (Y_SCREEN/2) - 150, ALLEGRO_ALIGN_CENTER, "DOWN");
    }
    else if (flag == 2) {
        al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), X_SCREEN/2, (Y_SCREEN/2) - 150, ALLEGRO_ALIGN_CENTER, "JUMP");
    }
    else if (flag == 3) {
        al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), X_SCREEN/2, (Y_SCREEN/2) - 150, ALLEGRO_ALIGN_CENTER, "LEFT");
    }
    else if (flag == 4) {
        al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), X_SCREEN/2, (Y_SCREEN/2) - 150, ALLEGRO_ALIGN_CENTER, "RIGHT");
    }
    else if (flag == 5) {
        al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), X_SCREEN/2, (Y_SCREEN/2) - 150, ALLEGRO_ALIGN_CENTER, "UP");
    }
    else if (flag == 6) {
        al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), X_SCREEN/2, (Y_SCREEN/2) - 150, ALLEGRO_ALIGN_CENTER, "SELECT");
    }
    
    al_flip_display();
}

/* Essa função recebe o player como parâmetro e, com base no estado atual dele e devolve
o ponteiro de qual sprite deve ser desenhada em tela.
- No ar e subindo, pode devolver as sprites JUMP_0 ou JUMP_1
- No ar e descendo, pode devolver as sprites JUMP_2 ou JUMP_3
- No ar, pode devolver a sprite JUMP_4
- Se abaixando, pode devolver as sprites DUCK_0 ou DUCK_1
- Se movendo, pode devolver as sprites MOVE_0 ou MOVE_1
- Parado, pode devolver as sprites IDLE_0 ou IDLE_1 */
ALLEGRO_BITMAP *get_player_sprite (player *element) {
    // Controle da alternância de sprites
    int frame = element->cur_frame % 2;

    // Enquanto está interagindo
    if (element->interact) {
        if (!frame) {
            return element->sprites->sprite[INTER_0];
        }
        else {
            return element->sprites->sprite[INTER_1];
        }    
    }

    // Enquanto está pulando
    if (!element->on_ground) {
        // Se estiver subindo
        if (element->yvel < -3) { 
            if (!frame) {
                return element->sprites->sprite[JUMP_0];
            }
            else {
                return element->sprites->sprite[JUMP_1];
            }
        }
        // Se estiver no ar
        else if ((element->yvel >= -3) && (element->yvel <= 3)) {
            return element->sprites->sprite[JUMP_4];
        }
        // Se estiver caindo
        else {
            if (!frame) {
                return element->sprites->sprite[JUMP_2];
            }
            else {
                return element->sprites->sprite[JUMP_3];
            }
        }
    }

    // Enquando está se abaixando
    if (element->control->down) {
        if (!frame) {
            return element->sprites->sprite[DUCK_0];
        }
        else {
            return element->sprites->sprite[DUCK_1];
        }
    }

    // Enquanto está se movendo
    if (element->control->left || element->control->right) {
        if (!frame) {
            return element->sprites->sprite[MOVE_0];
        }
        else {
            return element->sprites->sprite[MOVE_1];
        }
    }

    // Enquando está parado
    if (!frame) {
        return element->sprites->sprite[IDLE_0];
    }
    else {
        return element->sprites->sprite[IDLE_1];
    }
}

/* Essa função calcula a posição da camera no eixo X para manter o player
centralizado na tela. Retorna o valor float do deslocamento da camera. */
float calculate_camera (player *element) {
    if (!element) {
        return 0;
    }

    // Subtraindo metade da largura da tela da posição X
    float camera_x = element->x - (X_SCREEN / 2);

    // Limite esquerdo da tela
    if (camera_x < 0) {
        camera_x = 0;
    }

    // limite direito da tela
    float max_camera_x = LEVEL_LIMIT - X_SCREEN;

    if (camera_x > max_camera_x) {
        camera_x = max_camera_x;
    }
    
    return camera_x;
}

/* Essa função desenha o background com efeito de rolagem. Recebe como parâmetro
o bitmap do fundo e a posição X atual da câmera. */
void draw_scrolling_background (ALLEGRO_BITMAP *background, float camera_x) {
    if (!background) {
        return;
    }

    // Posição X do fundo = - Posição da câmera mod largura da tela
    float background_x = -((int)camera_x % X_SCREEN);

    // Desenha o fundo na tela, a partir da posição X
    al_draw_bitmap(background, background_x, 0, 0);
    
    // Se a posição X de onde a primeira termina for menor que a largura da tela (a imagem não cobre toda a tela)
    if ((background_x + X_SCREEN) < X_SCREEN) {
        // Desenha o fundo de novo
        al_draw_bitmap(background, background_x + X_SCREEN, 0, 0);
    }
}

/* Essa função desenha o player na tela considerando a posição relativa à câmera.
Recebe como parâmetro a estrutura do player e a posição X atual da câmera. */
void draw_player_relative (player *element, float camera_x) {
    if (element->sprites) {
        // Decide qual sprite desenhar com base no estado atual
        ALLEGRO_BITMAP *sprite = get_player_sprite(element);        
        if (!sprite) {
            return;
        }
        
        // Se a face for 0, ativa o espelhamento horizontal
        int flag = 0;
        if (!element->face) {
            flag = ALLEGRO_FLIP_HORIZONTAL;
        }

        // Posição X relativa à câmera centralizada
        float x_pos = element->x - camera_x - (element->width / 2.0f);

        // Posição Y centralizada
        float y_aux = element->y + (PLAYER_SIDE_Y / 2.0f);
        float y_pos = y_aux - al_get_bitmap_height(sprite);

        // Desenha o sprite na posição calculada com a flag de espelhamento
        al_draw_bitmap(sprite, x_pos, y_pos, flag);
    }
}

/* Essa função é responsável pela navegação do player dentro do menu principal e
da tela de game over. Recebe o player como parâmetro e um ponteiro para um inteiro
que é a flag de qual opção está sendo selecionada no momento:
- Se está no menu principal:
    0 = "Iniciar jogo"
    1 = "Sair"
- Se está na tela de fim de jogo ou game over:
    0 = "Jogar de novo" / "Tentar de novo"
    1 = "Sair"
Quando alguma opção é selecionada, muda o estado atual do player, mudando de tela. */
void menu_nav (player *element, int *hover) {
    // Variável para selecionar a opçãp do menu
    int select = 0;

    // Quando aperta para baixo
    if (element->control->down) {
        *hover += 1;
        if (*hover > 1) {
            *hover = 0;
        }
    }

    // Quando aperta para cima
    else if (element->control->up) {
        *hover -= 1;
        if (*hover < 0) {
            *hover = 1;
        }
    }

    // Quando aperta a seleção, confirma a escolha
    else if (element->control->select) {
        select = 1;
    }
    
    // Muda a tela atual do player
    if (element->cur_state == MAIN_MENU) {
        if (select && (*hover == 0)) {
            element->cur_state = GAME_START;
        }
        else if (select && (*hover == 1)) {
            element->cur_state = QUIT;
        }    
    }
    else if ((element->cur_state == GAME_OVER) || (element->cur_state == GAME_COMPLETE)) {
        if (select && (*hover == 0)) {
            // Reseta o player para o início do jogo
            element->x = 40.0;
            element->y = GROUND;
            element->health = 5;
            element->cur_lvl = LEVEL_1;
            element->cur_state = GAME_START;
        }
        else if (select && (*hover == 1)) {
            element->cur_state = QUIT;
        }
    }
}

/* Essa função exibe o menu principal */
void catwalk_main_menu (Fonts *fonts, Backgrounds *backgrounds, int hover) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(backgrounds->bg[MAIN_MENU_BG], 0, 0, 0);
    //al_draw_text(fonts->font[FONT_BIG], al_map_rgb(0, 0, 0), X_SCREEN/2, (Y_SCREEN/2) - 170, ALLEGRO_ALIGN_CENTER, "CATWALK");

    if (hover == 0) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb((rand() % 256), (rand() % 256), (rand() % 256)), X_SCREEN/2, (Y_SCREEN/2) + 10, ALLEGRO_ALIGN_CENTER, "INICIAR");
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(0, 0, 0), X_SCREEN/2, (Y_SCREEN/2) + 60, ALLEGRO_ALIGN_CENTER, "SAIR");
    }
    else if (hover == 1) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(0, 0, 0), X_SCREEN/2, (Y_SCREEN/2) + 10, ALLEGRO_ALIGN_CENTER, "INICIAR");
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb((rand() % 256), (rand() % 256), (rand() % 256)), X_SCREEN/2, (Y_SCREEN/2) + 60, ALLEGRO_ALIGN_CENTER, "SAIR");
    }

    al_flip_display();
}

/* Essa função exibe a HUD na tela do jogo */
void catwalk_hud (Fonts *fonts, player *element) {
    // Indicador da fase
    if (element->cur_lvl == LEVEL_1) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(255, 255, 255), 10, 10, ALLEGRO_ALIGN_LEFT, "FASE 1");
    }
    else if (element->cur_lvl == LEVEL_2) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(255, 255, 255), 10, 10, ALLEGRO_ALIGN_LEFT, "FASE 2");    
    }
    else if (element->cur_lvl == LEVEL_3) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(255, 255, 255), 10, 10, ALLEGRO_ALIGN_LEFT, "FASE 3");
    }

    // Indicador de HP
    if (element->health == 5) {
        al_draw_bitmap(element->HP_ind->hp_ind[HP_5], (X_SCREEN - 250), 3, 0);
    }
    else if (element->health == 4) {
        al_draw_bitmap(element->HP_ind->hp_ind[HP_4], (X_SCREEN - 250), 3, 0);
    }
    else if (element->health == 3) {
        al_draw_bitmap(element->HP_ind->hp_ind[HP_3], (X_SCREEN - 250), 3, 0);
    }
    else if (element->health == 2) {
        al_draw_bitmap(element->HP_ind->hp_ind[HP_2], (X_SCREEN - 250), 3, 0);
    }
    else if (element->health == 1) {
        al_draw_bitmap(element->HP_ind->hp_ind[HP_1], (X_SCREEN - 250), 3, 0);
    }
    else if (element->health == 0) {
        al_draw_bitmap(element->HP_ind->hp_ind[HP_0], (X_SCREEN - 250), 3, 0);
    }
}

/* Essa função exibe a fase 1 do jogo */
void catwalk_level_1 (Fonts *fonts, Backgrounds *background, player *element, Obstacle *obstacles) {
    al_clear_to_color(al_map_rgb(0, 0, 0));

    // Calculando posição da câmera
    float camera_x = calculate_camera(element);
    draw_scrolling_background(background->bg[LEVEL_1_BG], camera_x);

    // Desenhando os obstáculos na tela
    draw_obstacles(obstacles, camera_x);

    // Desenhando o player na tela
    draw_player_relative(element, camera_x);

    // Desenhando o HUD na tela
    catwalk_hud(fonts, element);

    al_flip_display();
}

/* Essa função exibe a fase 2 do jogo */
void catwalk_level_2 (Fonts *fonts, Backgrounds *background, player *element, Obstacle *obstacles) {
    al_clear_to_color(al_map_rgb(0, 0, 0));

    // Calculando posição da câmera
    float camera_x = calculate_camera(element);
    draw_scrolling_background(background->bg[LEVEL_2_BG], camera_x);

    // Desenhando os obstáculos na tela
    draw_obstacles(obstacles, camera_x);

    // Desenhando o player na tela
    draw_player_relative(element, camera_x);

    // Desenhando o HUD na tela
    catwalk_hud(fonts, element);

    al_flip_display();
}

/* Essa função exibe a fase 3 do jogo */
void catwalk_level_3 (Fonts *fonts, Backgrounds *background, player *element, Obstacle *obstacles) {
    al_clear_to_color(al_map_rgb(0, 0, 0));

    // Calculando posição da câmera
    float camera_x = calculate_camera(element);
    draw_scrolling_background(background->bg[LEVEL_3_BG], camera_x);

    // Desenhando os obstáculos na tela
    draw_obstacles(obstacles, camera_x);

    // Desenhando o player na tela
    draw_player_relative(element, camera_x);

    // Desenhando o HUD na tela
    catwalk_hud(fonts, element);

    al_flip_display();
}

/* Essa função exibe a tela de game over */
void catwalk_game_over (Backgrounds *backgrounds, Fonts *fonts, player *element, int hover) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(backgrounds->bg[GAME_OVER_BG], 0, 0, 0);

    catwalk_hud(fonts, element);
    //al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), X_SCREEN/2, Y_SCREEN/4, ALLEGRO_ALIGN_CENTER, "GAME OVER");

    if (hover == 0) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb((rand() % 256), (rand() % 256), (rand() % 256)), X_SCREEN/2, (Y_SCREEN/2) + 10, ALLEGRO_ALIGN_CENTER, "TENTAR DE NOVO");
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(0, 0, 0), X_SCREEN/2, (Y_SCREEN/2) + 60, ALLEGRO_ALIGN_CENTER, "SAIR");
    }
    else if (hover == 1) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(0, 0, 0), X_SCREEN/2, (Y_SCREEN/2) + 10, ALLEGRO_ALIGN_CENTER, "TENTAR DE NOVO");
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb((rand() % 256), (rand() % 256), (rand() % 256)), X_SCREEN/2, (Y_SCREEN/2) + 60, ALLEGRO_ALIGN_CENTER, "SAIR");
    }

    al_flip_display();
}

/* Essa função exibe a tela de conclusão do jogo */
void catwalk_end (Backgrounds *backgrouds, Fonts *fonts, player *element, int hover) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_bitmap(backgrouds->bg[GAME_COMPLETE_BG], 0, 0, 0);

    //al_draw_text(fonts->font[FONT_MEDIUM], al_map_rgb(255, 255, 255), X_SCREEN/2, Y_SCREEN/4, ALLEGRO_ALIGN_CENTER, "PARABENS");
    //al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(255, 255, 255), X_SCREEN/2, Y_SCREEN/3, ALLEGRO_ALIGN_CENTER, "VOCE CHEGOU AO DESTINO!");

    if (hover == 0) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb((rand() % 256), (rand() % 256), (rand() % 256)), X_SCREEN/2, (Y_SCREEN/2) + 10, ALLEGRO_ALIGN_CENTER, "JOGAR DE NOVO");
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(0, 0, 0), X_SCREEN/2, (Y_SCREEN/2) + 60, ALLEGRO_ALIGN_CENTER, "SAIR");
    }
    else if (hover == 1) {
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb(0, 0, 0), X_SCREEN/2, (Y_SCREEN/2) + 10, ALLEGRO_ALIGN_CENTER, "JOGAR DE NOVO");
        al_draw_text(fonts->font[FONT_SMALL], al_map_rgb((rand() % 256), (rand() % 256), (rand() % 256)), X_SCREEN/2, (Y_SCREEN/2) + 60, ALLEGRO_ALIGN_CENTER, "SAIR");
    }

    al_flip_display();
}