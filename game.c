#include <stdio.h>
#include <stdbool.h>
#include "game_structs.h"
#include "actions.h"

/**
 * Applique le déplacement avec la logique "Pacman" (bord opposé).
 * La grille est strictement de 100x100.
 */
void move_player(GameState *game, int p_idx, int dx, int dy) {
    Player *p = &game->players[p_idx];

    // Calcul des nouvelles coordonnées avec protection contre les nombres négatifs
    p->x = (p->x + dx + 100) % 100; 
    p->y = (p->y + dy + 100) % 100; 

    // Marquage automatique : la case prend l'ID du joueur 
    game->map[p->y][p->x].owner_id = p->id;
}

/**
 * Gère une action unique, vérifie les crédits et applique le coût.
 */
void handle_action(GameState *game, int p_idx, char action) {
    Player *p = &game->players[p_idx];

    switch (action) {
        // MOVE (1 case) -> Coût : 1 
        case ACTION_MOVE_L: if (p->credits >= 1) { move_player(game, p_idx, -1, 0); p->credits -= 1; } break;
        case ACTION_MOVE_R: if (p->credits >= 1) { move_player(game, p_idx, 1, 0);  p->credits -= 1; } break;
        case ACTION_MOVE_U: if (p->credits >= 1) { move_player(game, p_idx, 0, -1); p->credits -= 1; } break;
        case ACTION_MOVE_D: if (p->credits >= 1) { move_player(game, p_idx, 0, 1);  p->credits -= 1; } break;

        // TELEPORT (Saut de 8 cases) -> Coût : 2 
        case ACTION_TELEPORT_L: if (p->credits >= 2) { move_player(game, p_idx, -8, 0); p->credits -= 2; } break;
        case ACTION_TELEPORT_R: if (p->credits >= 2) { move_player(game, p_idx, 8, 0);  p->credits -= 2; } break;
        case ACTION_TELEPORT_U: if (p->credits >= 2) { move_player(game, p_idx, 0, -8); p->credits -= 2; } break;
        case ACTION_TELEPORT_D: if (p->credits >= 2) { move_player(game, p_idx, 0, 8);  p->credits -= 2; } break;

        // DASH (Déplacement de 8 cases) -> Coût : 10 
        case ACTION_DASH_L: if (p->credits >= 10) { for(int i=0; i<8; i++) move_player(game, p_idx, -1, 0); p->credits -= 10; } break;
        case ACTION_DASH_R: if (p->credits >= 10) { for(int i=0; i<8; i++) move_player(game, p_idx, 1, 0);  p->credits -= 10; } break;
        case ACTION_DASH_U: if (p->credits >= 10) { for(int i=0; i<8; i++) move_player(game, p_idx, 0, -1); p->credits -= 10; } break;
        case ACTION_DASH_D: if (p->credits >= 10) { for(int i=0; i<8; i++) move_player(game, p_idx, 0, 1);  p->credits -= 10; } break;

        // STILL (Pas d'action) -> Coût : 1 
        case ACTION_STILL: if (p->credits >= 1) { p->credits -= 1; } break;

        default: break;
    }
}

/**
 * Exécute un tour de jeu complet pour tous les joueurs.
 */
void update_game(GameState *game) {
    bool anyone_has_credits = false;

    for (int i = 0; i < game->nb_players; i++) {
        Player *p = &game->players[i];

        // Un joueur ne joue que s'il a encore des crédits 
        if (p->credits > 0) {
            anyone_has_credits = true;
            
            // Appel de la fonction du Bot (.so) 
            if (p->get_action != NULL) {
                char action = p->get_action();
                handle_action(game, i, action);
            }
        } else {
            p->is_active = false;
        }
    }

    // Le jeu s'arrête quand tous les crédits sont épuisés 
    if (!anyone_has_credits) {
        game->game_over = true;
    }
}