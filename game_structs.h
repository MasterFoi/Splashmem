#ifndef GAME_STRUCTS_H
#define GAME_STRUCTS_H

#include <SDL3/SDL.h>
#include <stdbool.h>
#include "actions.h"

#define GRID_SIZE 100
#define MAX_PLAYERS 4
#define INITIAL_CREDITS 9000

typedef struct {
    int owner_id; // 0 si vide, sinon ID du joueur (1-4)
} Cell;

typedef struct {
    int id;
    int x, y;          // Coordonnées
    int credits;       // Points restants
    SDL_Color color;   // Couleur unique
    void* lib_handle;  // Pour dlclose()
    char (*get_action)(void); // Pointeur vers la fonction de la DLL
    bool is_active;    // Faux si crédit <= 0
} Player;

typedef struct {
    Cell map[GRID_SIZE][GRID_SIZE]; // Corrigé : map au lieu de grid
    Player players[MAX_PLAYERS];
    int nb_players;                 // Corrigé : nb_players au lieu de player_count
    bool game_over;                 // Corrigé : game_over au lieu de is_running
} GameState;

// --- Utilitaires de robustesse ---
static inline int wrap_coord(int val) {
    return (val % GRID_SIZE + GRID_SIZE) % GRID_SIZE;
}

#endif