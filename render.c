#include <SDL3/SDL.h>
#include "game_structs.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800
#define CELL_SIZE (WINDOW_WIDTH / GRID_SIZE) // 8 pixels par case pour 800px

/**
 * Dessine la grille et les joueurs
 */
void render_frame(GameState *game, SDL_Renderer *renderer) {
    // 1. Effacer l'écran (Fond noir)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // 2. Dessiner les cases marquées
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            int owner = game->map[y][x].owner_id;
            
            if (owner > 0) {
                // On récupère la couleur du joueur qui possède la case [cite: 12]
                SDL_Color c = game->players[owner - 1].color;
                SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, 255);
                
                SDL_FRect rect = {
                    (float)(x * CELL_SIZE),
                    (float)(y * CELL_SIZE),
                    (float)CELL_SIZE,
                    (float)CELL_SIZE
                };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    // 3. Dessiner les bordures de la grille (optionnel, pour la clarté)
    SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
    for (int i = 0; i <= GRID_SIZE; i++) {
        SDL_RenderLine(renderer, i * CELL_SIZE, 0, i * CELL_SIZE, WINDOW_HEIGHT);
        SDL_RenderLine(renderer, 0, i * CELL_SIZE, WINDOW_WIDTH, i * CELL_SIZE);
    }

    // 4. Dessiner les joueurs (Curseurs blancs pour les repérer)
    for (int i = 0; i < game->nb_players; i++) {
        if (game->players[i].credits > 0) {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_FRect player_rect = {
                (float)(game->players[i].x * CELL_SIZE),
                (float)(game->players[i].y * CELL_SIZE),
                (float)CELL_SIZE,
                (float)CELL_SIZE
            };
            SDL_RenderFillRect(renderer, &player_rect);
        }
    }

    // 5. Afficher le résultat
    SDL_RenderPresent(renderer);
}