//Adao SIMAO & Paulino FOI JUNIOR
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <dlfcn.h>
#include <SDL3/SDL.h>

#include "actions.h"
#include "game_structs.h"

// Prototypes des fonctions définies dans game.c et render.c
void update_game(GameState *game);
void render_frame(GameState *game, SDL_Renderer *renderer);

// Couleurs officielles pour les 4 joueurs 
static SDL_Color PLAYER_COLORS[4] = {
    {255, 50, 50, 255},   // Rouge
    {50, 255, 50, 255},   // Vert
    {50, 50, 255, 255},   // Bleu
    {255, 255, 50, 255}   // Jaune
};

/**
 * Charge dynamiquement un bot depuis un fichier .so [cite: 15, 47, 51]
 */
bool load_player(Player *p, const char *path, int id) {
    p->lib_handle = dlopen(path, RTLD_LAZY);
    if (!p->lib_handle) {
        fprintf(stderr, "Erreur dlopen (%s): %s\n", path, dlerror());
        return false;
    }

    // Récupération de la fonction obligatoire get_action [cite: 33, 48]
    p->get_action = (char (*)(void))dlsym(p->lib_handle, "get_action");
    char *error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "Erreur dlsym (%s): %s\n", path, error);
        dlclose(p->lib_handle);
        return false;
    }

    p->id = id + 1;
    p->credits = 9000; // Crédit initial fixe 
    p->color = PLAYER_COLORS[id];
    p->is_active = true;

    // Espacement identique au démarrage [cite: 9]
    // Pour 4 joueurs sur 100 cases, on les place aux coins ou en ligne
    p->x = (id % 2 == 0) ? 20 : 70;
    p->y = (id < 2) ? 20 : 70;

    return true;
}

int main(int argc, char *argv[]) {
    // Vérification des arguments (min 1 bot, max 4) [cite: 2, 51]
    if (argc < 2) {
        fprintf(stderr, "Usage: %s ./bot1.so [./bot2.so ...]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // 1. Initialisation de l'état du jeu
    GameState game = {0};
    game.nb_players = (argc - 1 > 4) ? 4 : argc - 1;

    for (int i = 0; i < game.nb_players; i++) {
        if (!load_player(&game.players[i], argv[i + 1], i)) {
            return EXIT_FAILURE;
        }
    }

    // 2. Initialisation SDL3 [cite: 61, 62]
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow("Splashmem IA", 800, 800, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

    if (!window || !renderer) {
        fprintf(stderr, "SDL Window/Renderer Error\n");
        return EXIT_FAILURE;
    }

    // 3. Boucle de jeu principale [cite: 13]
    bool quit = false;
    SDL_Event event;

    while (!quit && !game.game_over) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) quit = true;
        }

        // Logique : demande l'action au bot et met à jour la grille
        update_game(&game);

        // Rendu : dessine la grille 100x100 [cite: 8, 11]
        render_frame(&game, renderer);

        // Tick rate pour que l'humain puisse suivre (env. 60 FPS)
        SDL_Delay(16); 
    }

    // 4. Nettoyage final (Valgrind-clean) [cite: 66]
    printf("Fin de partie. Analyse des résultats...\n");
// Comptage des cases pour déterminer le gagnant 
    int scores[4] = {0}; 
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            int owner = game.map[y][x].owner_id;
            if (owner > 0 && owner <= game.nb_players) {
                scores[owner - 1]++;
            }
        }
    }

    // Affichage du classement
    int max_score = -1;
    int champion_id = -1;

    printf("\n=== RESULTATS GLOBAUX ===\n");
    for (int i = 0; i < game.nb_players; i++) {
        printf("Joueur %d : %d cases marquees\n", game.players[i].id, scores[i]);
        
        if (scores[i] > max_score) {
            max_score = scores[i];
            champion_id = game.players[i].id;
        }
    }

    printf("\n LE CHAMPION EST LE JOUEUR %d avec %d cases ! \n\n", champion_id, max_score);

    // Fermeture propre des bibliothèques
    for (int i = 0; i < game.nb_players; i++) {
        if (game.players[i].lib_handle) dlclose(game.players[i].lib_handle);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}