// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>

#include "Assets.h"
#include "Joystick.h"
#include "Player.h"
#include "Screen.h"

int main () {
    srand(clock());

    // Faz a preparação de requisitos da biblioteca Allegro
    al_init();

    // Faz a inicialização dos addons
    al_init_font_addon();           // Carregar fontes
    al_init_image_addon();          // Carregar imagens/sprites
    al_init_ttf_addon();            // Carregar fontes ttf

    // Cria uma janela para o programa 
    ALLEGRO_DISPLAY* disp = al_create_display(X_SCREEN, Y_SCREEN);
    ALLEGRO_BITMAP* icon = al_load_bitmap("assets/sprites/icon.png");
    al_set_display_icon(disp, icon);

    // Habilitando a entrada no jogo
    al_install_joystick();
    al_install_keyboard();

    // Iniciando timer do jogo (60fps)
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);
    al_start_timer(timer);

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();                   // Cria a fila de eventos
    al_register_event_source(queue, al_get_keyboard_event_source());        // Captura eventos de teclado
	al_register_event_source(queue, al_get_display_event_source(disp));     // Captura eventos de display
	al_register_event_source(queue, al_get_timer_event_source(timer));      // Captura eventos de relógio
    
    // Carregando assets
    Backgrounds *backgrounds = load_backgrounds();

    if (!backgrounds) {
        fprintf(stderr, "Erro ao carregar backgrounds.\n");
        return -1;   
    }

    Fonts *fonts = load_fonts();

    if (!fonts) {
        fprintf(stderr, "Erro ao carregar fontes.\n");
        return -1;   
    }

    // Criando player
    player *player_1 = player_create();

    if (!player_1) {
        fprintf(stderr, "Erro ao criar player.\n");
        return -1;
    }

    // Criando obstáculos
    Catwalk_obstacles *obstacles = init_obstacles();

    if (!obstacles) {
        fprintf(stderr, "Erro ao criar obstáculos.\n");
        return -1;
    }

    // Loop principal do jogo
    ALLEGRO_EVENT event;    // Guarda um evento capturado

    int menu_hover = 0;
    int damage_cooldown = 0;
    Obstacle *cur_lvl = NULL;
    Obstacle *cur_hit = NULL;

    while(1) {
        // Captura eventos da fila, inserindo na variável
		al_wait_for_event(queue, &event);

        // Se fechar a tela
        if ((event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) || (player_1->cur_state == QUIT)) {
            break;        
        }
        // Se pressionar uma tecla
        else if ((event.type == ALLEGRO_EVENT_KEY_DOWN) || (event.type == ALLEGRO_EVENT_KEY_UP)) {
            // Teste tela DEBUG
            if (event.keyboard.keycode == ALLEGRO_KEY_Q) {
                player_1->cur_lvl = LEVEL_2;
            }

            // Pegando qual tecla foi pressionada
            player_control(event.keyboard.keycode, player_1->control);

            // Se estiver em alguma tela de menu
            if ((player_1->cur_state == MAIN_MENU) || (player_1->cur_state == GAME_OVER) || (player_1->cur_state == GAME_COMPLETE)) {
                menu_nav(player_1, &menu_hover);
            }
        }
        // Atualização de tela
        else if (event.type == ALLEGRO_EVENT_TIMER) {
            update_player_position(player_1);

            // Exibe a fase de debug
            if (player_1->cur_state == DEBUG) {
                debug_level(fonts, backgrounds, player_1);
            }
            // Exibe o menu principal
            else if (player_1->cur_state == MAIN_MENU) {
                catwalk_main_menu(fonts, backgrounds, menu_hover);
            }
            // Exibe as fases do jogo
            else if (player_1->cur_state == GAME_START) {
                // Pegando a fila de obstáculos da fase atual
                cur_lvl = get_cur_lvl_obstacles(obstacles, player_1);

                // Atualiza a posição dos obstáculos que se movem
                update_obstacles(cur_lvl);

                // Verifica se player está colidindo
                cur_hit = get_collision_obstacle(cur_lvl, player_1);

                // Condição de interação para passar de fase
                if (player_1->interact) {
                    player_1->interact_timer++;

                    // Timer de animação de 2 segundos
                    if (player_1->interact_timer > 120) {
                        player_lvl_up(player_1); 
                    }
                }
                
                // Lógica dos obstáculos
                else {
                    // Se está colidindo
                    if (cur_hit) {
                        // Se colidir com o arranhador, passa de fase
                        if (cur_hit->type == SCRATCHER) {
                            player_1->interact = 1;
                        }
                        // Se colidir com qualquer outro, toma dano
                        else if (!damage_cooldown) {
                            player_1->health--;         // Perde 1 HP
                            damage_cooldown = 120;      // Cooldown de invencibilidade de 2 segundos

                            if (!health_check(player_1)) {
                                player_1->cur_state = GAME_OVER;
                            }
                            else {
                                player_1->yvel = -18;   // Gatinho dá um pulo quando toma dano
                            }
                        }
                    }
                    
                    // Lógica do cooldown de invencibilidade
                    if (damage_cooldown > 0) {
                        damage_cooldown--;
                    }
                }

                // Exibe a fase 1
                if (player_1->cur_lvl == LEVEL_1) {
                    catwalk_level_1(fonts, backgrounds, player_1, obstacles->obstacles[LEVEL_1]);
                }
                // Exibe a fase 2
                else if (player_1->cur_lvl == LEVEL_2) {
                    catwalk_level_2(fonts, backgrounds, player_1, obstacles->obstacles[LEVEL_2]);
                }
                // Exibe a fase 3
                else if (player_1->cur_lvl == LEVEL_3) {
                    catwalk_level_3(fonts, backgrounds, player_1, obstacles->obstacles[LEVEL_3]);
                }
            }
            // Exibe a tela de game over
            else if (player_1->cur_state == GAME_OVER) {
                catwalk_game_over(backgrounds, fonts, player_1, menu_hover);
		    }
            // Exibe a tela de jogo concluído
            else if (player_1->cur_state == GAME_COMPLETE) {
                catwalk_end(backgrounds, fonts, player_1, menu_hover);
            }
        }
	}

    // Liberando a memória
    destroy_hp_indicator(player_1->HP_ind);
    destroy_player_sprites(player_1->sprites);  
    destroy_obstacle_sprites(obstacles->sprites);
    destroy_backgrounds(backgrounds);
    destroy_fonts(fonts);
    destroy_joystick(player_1->control);
    destroy_player(player_1);
    destroy_obstacle_list(obstacles->obstacles[LEVEL_1]);
    destroy_obstacle_list(obstacles->obstacles[LEVEL_2]);
    destroy_obstacle_list(obstacles->obstacles[LEVEL_3]);
    destroy_catwalk_obstacles(obstacles);
    al_destroy_display(disp);
    al_destroy_bitmap(icon);
	al_destroy_timer(timer);
	al_destroy_event_queue(queue);
    
    al_uninstall_joystick();
    al_uninstall_keyboard();

    // Desligando addons
    al_shutdown_font_addon();
    al_shutdown_image_addon();
    al_shutdown_ttf_addon();

    return 0;
}
