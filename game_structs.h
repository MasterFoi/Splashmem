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
    int x, y;          
    int credits;       
    SDL_Color color;   
    
    // Pour dlclose()
    void* lib_handle;  
    char (*get_action)(void); 
    
    // Pour les bots textes
    bool is_text_bot;
    char *action_list;
    int num_actions;
    int current_action_idx;

    // Pour BOMB
    bool has_bomb;
    int bomb_x;
    int bomb_y;
    int bomb_timer;

    //Pour le clone du FORK
    bool fork_has_bomb;
    int fork_bomb_x;
    int fork_bomb_y;
    int fork_bomb_timer;

    // Pour MUTE & SWAP
    char status_effect;
    int status_timer;
    int swap_owner_id;

    // --- NOUVEAU : Pour FORK (Addendum) ---
    bool fork_active;    // Vrai si le clone est sur le terrain
    int fork_delay;      // Compte à rebours avant apparition (5 tours)
    int fork_duration;   // Durée de vie du clone (20 tours)
    int fork_x;          // Position X du clone
    int fork_y;          // Position Y du clone

    bool is_active;    
} Player;

typedef struct {
    Cell map[GRID_SIZE][GRID_SIZE]; 
    Player players[MAX_PLAYERS];
    int nb_players;                 
    bool game_over;                 
} GameState;

// Utilitaires de robustesse
static inline int wrap_coord(int val) {
    return (val % GRID_SIZE + GRID_SIZE) % GRID_SIZE;
}

#endif