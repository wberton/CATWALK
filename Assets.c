// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdio.h>
#include <stdlib.h>

#include "Assets.h"
#include "Screen.h"

/*Funções de carregamento de arquivos */
// Função responsável por carregar em memória todos as sprites do indicador de HP da HUD
HP_indicator_sprites *load_hp_indicator () {
    // Alocando memória para estrutura
    HP_indicator_sprites *element = (HP_indicator_sprites *) malloc(sizeof(HP_indicator_sprites) + (HP_TOTAL * sizeof(ALLEGRO_BITMAP *)));

    if (!element) {
        return NULL;
    }

    // Inicializando a memória
    memset(element, 0, sizeof(HP_indicator_sprites) + (HP_TOTAL * sizeof(ALLEGRO_BITMAP *)));

    element->size = HP_TOTAL;

    /* Carregando as sprites */
    element->hp_ind[HP_0] = al_load_bitmap("assets/sprites/hp/0.png");

    if (!element->hp_ind[HP_0]) {
        fprintf(stderr, "Erro, falha em hp_0.\n");
        return NULL;
    }

    element->hp_ind[HP_1] = al_load_bitmap("assets/sprites/hp/1.png");

    if (!element->hp_ind[HP_1]) {
        fprintf(stderr, "Erro, falha em hp_1.\n");
        return NULL;
    }

    element->hp_ind[HP_2] = al_load_bitmap("assets/sprites/hp/2.png");

    if (!element->hp_ind[HP_2]) {
        fprintf(stderr, "Erro, falha em hp_2.\n");
        return NULL;
    }

    element->hp_ind[HP_3] = al_load_bitmap("assets/sprites/hp/3.png");

    if (!element->hp_ind[HP_3]) {
        fprintf(stderr, "Erro, falha em hp_3.\n");
        return NULL;
    }

    element->hp_ind[HP_4] = al_load_bitmap("assets/sprites/hp/4.png");

    if (!element->hp_ind[HP_4]) {
        fprintf(stderr, "Erro, falha em hp_4.\n");
        return NULL;
    }

    element->hp_ind[HP_5] = al_load_bitmap("assets/sprites/hp/5.png");

    if (!element->hp_ind[HP_5]) {
        fprintf(stderr, "Erro, falha em hp_5.\n");
        return NULL;
    }

    return element;
}

// Função responsável por carregar em memória todas as sprites do player
Player_sprites *load_player_sprites () {
    // Alocando memória para estrutura
    Player_sprites *element = (Player_sprites *) malloc(sizeof(Player_sprites) + (P_SPRITES_TOTAL * sizeof(ALLEGRO_BITMAP *)));

    if (!element) {
        return NULL;
    }

    // Inicializando a memória
    memset(element, 0, sizeof(Player_sprites) + (P_SPRITES_TOTAL * sizeof(ALLEGRO_BITMAP *)));

    element->size = P_SPRITES_TOTAL;

    /* Carregando as sprites */
    // Sprites IDLE (parado em pé)
    element->sprite[IDLE_0] = al_load_bitmap("assets/sprites/player/idle/0.png");

    if (!element->sprite[IDLE_0]) {
        fprintf(stderr, "Erro, falha em idle/0.\n");
        return NULL;
    }

    element->sprite[IDLE_1] = al_load_bitmap("assets/sprites/player/idle/1.png");

    if (!element->sprite[IDLE_1]) {
        fprintf(stderr, "Erro, falha em idle/1.\n");
        return NULL;
    }

    // Sprites DUCK (abaixando)
    element->sprite[DUCK_0] = al_load_bitmap("assets/sprites/player/duck/0.png");

    if (!element->sprite[DUCK_0]) {
        fprintf(stderr, "Erro, falha em duck/0.\n");
        return NULL;
    }

    element->sprite[DUCK_1] = al_load_bitmap("assets/sprites/player/duck/1.png");

    if (!element->sprite[DUCK_1]) {
        fprintf(stderr, "Erro, falha em duck/1.\n");
        return NULL;
    }

    // Sprites MOVE (andando em pé)
    element->sprite[MOVE_0] = al_load_bitmap("assets/sprites/player/move/0.png");

    if (!element->sprite[MOVE_0]) {
        fprintf(stderr, "Erro, falha em move/0.\n");
        return NULL;
    }

    element->sprite[MOVE_1] = al_load_bitmap("assets/sprites/player/move/1.png");

    if (!element->sprite[MOVE_1]) {
        fprintf(stderr, "Erro, falha em move/1.\n");
        return NULL;
    }

    // Sprites JUMP (pulando)
    element->sprite[JUMP_0] = al_load_bitmap("assets/sprites/player/jump/0.png");

    if (!element->sprite[JUMP_0]) {
        fprintf(stderr, "Erro, falha em jump/0.\n");
        return NULL;
    }

    element->sprite[JUMP_1] = al_load_bitmap("assets/sprites/player/jump/1.png");

    if (!element->sprite[JUMP_1]) {
        fprintf(stderr, "Erro, falha em jump/1.\n");
        return NULL;
    }

    element->sprite[JUMP_2] = al_load_bitmap("assets/sprites/player/jump/2.png");

    if (!element->sprite[JUMP_2]) {
        fprintf(stderr, "Erro, falha em jump/2.\n");
        return NULL;
    }

    element->sprite[JUMP_3] = al_load_bitmap("assets/sprites/player/jump/3.png");

    if (!element->sprite[JUMP_3]) {
        fprintf(stderr, "Erro, falha em jump/3.\n");
        return NULL;
    }

    element->sprite[JUMP_4] = al_load_bitmap("assets/sprites/player/jump/4.png");

    if (!element->sprite[JUMP_4]) {
        fprintf(stderr, "Erro, falha em jump/4.\n");
        return NULL;
    }

    // Sprites INTER (interagindo)
    element->sprite[INTER_0] = al_load_bitmap("assets/sprites/player/inter/0.png");

    if (!element->sprite[INTER_0]) {
        fprintf(stderr, "Erro, falha em inter/0.\n");
        return NULL;
    }
    
    element->sprite[INTER_1] = al_load_bitmap("assets/sprites/player/inter/1.png");

    if (!element->sprite[INTER_1]) {
        fprintf(stderr, "Erro, falha em inter/1.\n");
        return NULL;
    }

    return element;
}

// Função responsável por carregar em memória todas as sprites dos obstáculos
Obstacle_sprites *load_obstacle_sprites () {
    // Alocando memória para estrutura
    Obstacle_sprites *element = (Obstacle_sprites *) malloc(sizeof(Obstacle_sprites) + (O_SPRITES_TOTAL * sizeof(ALLEGRO_BITMAP *)));

    if (!element) {
        return NULL;
    }

    // Inicializando a memória
    memset(element, 0, sizeof(Obstacle_sprites) + (O_SPRITES_TOTAL * sizeof(ALLEGRO_BITMAP *)));

    element->size = O_SPRITES_TOTAL;

    element->sprite[HYDRANT] = al_load_bitmap("assets/sprites/obs/0.png");

    /* Carregando as sprites */
    if (!element->sprite[HYDRANT]) {
        fprintf(stderr, "Erro, falha em obs/0.\n");
        return NULL;
    }

    element->sprite[TRASHCAN] = al_load_bitmap("assets/sprites/obs/1.png");

    if (!element->sprite[TRASHCAN]) {
        fprintf(stderr, "Erro, falha em obs/1.\n");
        return NULL;
    }

    element->sprite[BROKENGLASS] = al_load_bitmap("assets/sprites/obs/2.png");

    if (!element->sprite[BROKENGLASS]) {
        fprintf(stderr, "Erro, falha em obs/2.\n");
        return NULL;
    }

    element->sprite[MANHOLE] = al_load_bitmap("assets/sprites/obs/3.png");

    if (!element->sprite[MANHOLE]) {
        fprintf(stderr, "Erro, falha em obs/3.\n");
        return NULL;
    }

    element->sprite[OLDLADY] = al_load_bitmap("assets/sprites/obs/4.png");

    if (!element->sprite[OLDLADY]) {
        fprintf(stderr, "Erro, falha em obs/4.\n");
        return NULL;
    }

    element->sprite[PASSINGCAR] = al_load_bitmap("assets/sprites/obs/5.png");

    if (!element->sprite[PASSINGCAR]) {
        fprintf(stderr, "Erro, falha em obs/5.\n");
        return NULL;
    }

    element->sprite[SCRATCHER] = al_load_bitmap("assets/sprites/obs/6.png");

    if (!element->sprite[SCRATCHER]) {
        fprintf(stderr, "Erro, falha em obs/6.\n");
        return NULL;
    }
    
    return element;
}

// Função responsável por carregar em memória todas as imagens de fundo
Backgrounds *load_backgrounds () {
    // Alocando memória para estrutura
    Backgrounds *element = (Backgrounds *) malloc(sizeof(Backgrounds) + (BG_TOTAL * sizeof(ALLEGRO_BITMAP *)));

    if (!element) {
        return NULL;
    }

    // Inicializando a memória
    memset(element, 0, sizeof(Backgrounds) + (BG_TOTAL * sizeof(ALLEGRO_BITMAP *)));

    element->size = BG_TOTAL;

    /* Carregando os fundos*/
    element->bg[DEBUG_BG] = al_load_bitmap("assets/bgs/debug.png");

    if (!element->bg[DEBUG_BG]) {
        fprintf(stderr, "Erro, falha em debug.\n");
        return NULL;
    }

    element->bg[MAIN_MENU_BG] = al_load_bitmap("assets/bgs/main_menu.png");

    if (!element->bg[MAIN_MENU_BG]) {
        fprintf(stderr, "Erro, falha em main_menu.\n");
        return NULL;
    }
    
    element->bg[GAME_OVER_BG] = al_load_bitmap("assets/bgs/game_over.png");

    if (!element->bg[GAME_OVER_BG]) {
        fprintf(stderr, "Erro, falha em game_over.\n");
        return NULL;
    }
    
    element->bg[GAME_COMPLETE_BG] = al_load_bitmap("assets/bgs/game_complete.png");

    if (!element->bg[MAIN_MENU_BG]) {
        fprintf(stderr, "Erro, falha em game_complete.\n");
        return NULL;
    }

    element->bg[LEVEL_1_BG] = al_load_bitmap("assets/bgs/level1.png");

    if (!element->bg[LEVEL_1_BG]) {
        fprintf(stderr, "Erro, falha em level1.\n");
        return NULL;
    }

    element->bg[LEVEL_2_BG] = al_load_bitmap("assets/bgs/level2.png");

    if (!element->bg[LEVEL_2_BG]) {
        fprintf(stderr, "Erro, falha em level2.\n");
        return NULL;
    }

    element->bg[LEVEL_3_BG] = al_load_bitmap("assets/bgs/level3.png");

    if (!element->bg[LEVEL_3_BG]) {
        fprintf(stderr, "Erro, falha em level3.\n");
        return NULL;
    }

    return element;
}

// Função responsável por carregar em memória todas as fontes ttf usadas no jogo
Fonts *load_fonts () {
    // Alocando memória para estrutura
    Fonts *element = (Fonts *) malloc(sizeof(Fonts) + (FONT_TOTAL * sizeof(ALLEGRO_FONT *)));

    if (!element) {
        return NULL;
    }

    // Inicializando a memória
    memset(element, 0, sizeof(Fonts) + (FONT_TOTAL * sizeof(ALLEGRO_FONT *)));

    element->size = FONT_TOTAL;

    /* Carregando as fontes */
    element->font[FONT_BIG] = al_load_font("assets/fonts/font.ttf", FONT_BIG_SIZE, 0);

    if (!element->font[FONT_BIG]) {
        fprintf(stderr, "Erro, falha em big.\n");
        return NULL;
    }

    element->font[FONT_MEDIUM] = al_load_font("assets/fonts/font.ttf", FONT_MEDIUM_SIZE, 0);

    if (!element->font[FONT_MEDIUM]) {
        fprintf(stderr, "Erro, falha em medium.\n");
        return NULL;
    }

    element->font[FONT_SMALL] = al_load_font("assets/fonts/font.ttf", FONT_SMALL_SIZE, 0);

    if (!element->font[FONT_SMALL]) {
        fprintf(stderr, "Erro, falha em small.\n");
        return NULL;
    }

    return element;
}

/* Funções de limpeza */
// Função responsável por liberar a memória de todos as sprites do indicador de HP da HUD
void destroy_hp_indicator (HP_indicator_sprites *element) {
    if (element) {
        if (element->hp_ind[HP_0]) {
            al_destroy_bitmap(element->hp_ind[HP_0]);
        }
        if (element->hp_ind[HP_1]) {
            al_destroy_bitmap(element->hp_ind[HP_1]);
        }
        if (element->hp_ind[HP_2]) {
            al_destroy_bitmap(element->hp_ind[HP_2]);
        }
        if (element->hp_ind[HP_3]) {
            al_destroy_bitmap(element->hp_ind[HP_3]);
        }
        free(element);
    }
}

// Função responsável por liberar a memória de todas as sprites do player
void destroy_player_sprites (Player_sprites *element) {
    if (element) {
        if (element->sprite[IDLE_0]) {
            al_destroy_bitmap(element->sprite[IDLE_0]);
        }
        if (element->sprite[IDLE_1]) {
            al_destroy_bitmap(element->sprite[IDLE_1]);
        }
        if (element->sprite[DUCK_0]) {
            al_destroy_bitmap(element->sprite[DUCK_0]);
        }
        if (element->sprite[DUCK_1]) {
            al_destroy_bitmap(element->sprite[DUCK_1]);
        }
        if (element->sprite[MOVE_0]) {
            al_destroy_bitmap(element->sprite[MOVE_0]);
        }
        if (element->sprite[MOVE_1]) {
            al_destroy_bitmap(element->sprite[MOVE_1]);
        }
        if (element->sprite[JUMP_0]) {
            al_destroy_bitmap(element->sprite[JUMP_0]);
        }
        if (element->sprite[JUMP_1]) {
            al_destroy_bitmap(element->sprite[JUMP_1]);
        }
        if (element->sprite[JUMP_2]) {
            al_destroy_bitmap(element->sprite[JUMP_2]);
        }
        if (element->sprite[JUMP_3]) {
            al_destroy_bitmap(element->sprite[JUMP_3]);
        }
        if (element->sprite[JUMP_4]) {
            al_destroy_bitmap(element->sprite[JUMP_4]);
        }
        if (element->sprite[INTER_0]) {
            al_destroy_bitmap(element->sprite[INTER_0]);
        }
        if (element->sprite[INTER_1]) {
            al_destroy_bitmap(element->sprite[INTER_1]);
        } 
        free(element);    
    }
}

// Função responsável por liberar a memória de todas as sprites dos obstáculos
void destroy_obstacle_sprites (Obstacle_sprites *element) {
    if (element) {
        if (element->sprite[HYDRANT]) {
            al_destroy_bitmap(element->sprite[HYDRANT]);
        }
        if (element->sprite[TRASHCAN]) {
            al_destroy_bitmap(element->sprite[TRASHCAN]);
        }
        if (element->sprite[BROKENGLASS]) {
            al_destroy_bitmap(element->sprite[BROKENGLASS]);
        }
        if (element->sprite[MANHOLE]) {
            al_destroy_bitmap(element->sprite[MANHOLE]);
        }
        if (element->sprite[OLDLADY]) {
            al_destroy_bitmap(element->sprite[OLDLADY]);
        }
        if (element->sprite[PASSINGCAR]) {
            al_destroy_bitmap(element->sprite[PASSINGCAR]);
        }
        if (element->sprite[SCRATCHER]) {
            al_destroy_bitmap(element->sprite[SCRATCHER]);
        }
        free(element);
    }
}

// Função responsável por liberar a memória de todas as imagens de fundo
void destroy_backgrounds (Backgrounds *element) {
    if (element) {
        if (element->bg[DEBUG_BG]) {
            al_destroy_bitmap(element->bg[DEBUG_BG]);
        }
        if (element->bg[MAIN_MENU_BG]) {
            al_destroy_bitmap(element->bg[MAIN_MENU_BG]);
        }
        if (element->bg[GAME_OVER_BG]) {
            al_destroy_bitmap(element->bg[GAME_OVER_BG]);
        }
        if (element->bg[GAME_COMPLETE_BG]) {
            al_destroy_bitmap(element->bg[GAME_COMPLETE_BG]);
        }
        if (element->bg[LEVEL_1_BG]) {
            al_destroy_bitmap(element->bg[LEVEL_1_BG]);
        }
        if (element->bg[LEVEL_2_BG]) {
            al_destroy_bitmap(element->bg[LEVEL_2_BG]);
        }
        if (element->bg[LEVEL_3_BG]) {
            al_destroy_bitmap(element->bg[LEVEL_3_BG]);
        }
        free(element);
    }
}

// Função responsável por liberar a memória de todas as fontes ttf usadas no jogo
void destroy_fonts (Fonts *element) {
    if (element) {
        if (element->font[FONT_BIG]) {
            al_destroy_font(element->font[FONT_BIG]);
        }
        if (element->font[FONT_MEDIUM]) {
            al_destroy_font(element->font[FONT_MEDIUM]);
        }
        if (element->font[FONT_SMALL]) {
            al_destroy_font(element->font[FONT_SMALL]);
        }
        free(element);   
    }
}