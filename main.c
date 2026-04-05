//Adao SIMAO & Paulino FOI JUNIOR
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <dlfcn.h>
#include <SDL3/SDL.h>

#include "actions.h"
#include "game_structs.h"

void update_game(GameState *game);
void render_frame(GameState *game, SDL_Renderer *renderer);

static SDL_Color PLAYER_COLORS[4] = {
    {255, 50, 50, 255},   // Rouge
    {50, 255, 50, 255},   // Vert
    {50, 50, 255, 255},   // Bleu
    {255, 255, 50, 255}   // Jaune
};

// Fonction utilitaire pour traduire le texte en code d'action
char parse_action_string(const char* str) {
    if (strstr(str, "ACTION_MOVE_L")) return ACTION_MOVE_L;
    if (strstr(str, "ACTION_MOVE_R")) return ACTION_MOVE_R;
    if (strstr(str, "ACTION_MOVE_U")) return ACTION_MOVE_U;
    if (strstr(str, "ACTION_MOVE_D")) return ACTION_MOVE_D;
    if (strstr(str, "ACTION_DASH_L")) return ACTION_DASH_L;
    if (strstr(str, "ACTION_DASH_R")) return ACTION_DASH_R;
    if (strstr(str, "ACTION_DASH_U")) return ACTION_DASH_U;
    if (strstr(str, "ACTION_DASH_D")) return ACTION_DASH_D;
    if (strstr(str, "ACTION_TELEPORT_L")) return ACTION_TELEPORT_L;
    if (strstr(str, "ACTION_TELEPORT_R")) return ACTION_TELEPORT_R;
    if (strstr(str, "ACTION_TELEPORT_U")) return ACTION_TELEPORT_U;
    if (strstr(str, "ACTION_TELEPORT_D")) return ACTION_TELEPORT_D;
    if (strstr(str, "ACTION_BOMB")) return ACTION_BOMB;
    if (strstr(str, "ACTION_FORK")) return ACTION_FORK;
    if (strstr(str, "ACTION_CLEAN")) return ACTION_CLEAN;
    if (strstr(str, "ACTION_MUTE")) return ACTION_MUTE;
    if (strstr(str, "ACTION_SWAP")) return ACTION_SWAP;
    return ACTION_STILL;
}

/**
 * Charge un joueur (.so ou .txt)
 */
bool load_player(Player *p, const char *path, int id) {
    p->id = id + 1;
    p->credits = INITIAL_CREDITS;
    p->color = PLAYER_COLORS[id];
    p->is_active = true;
    p->x = (id % 2 == 0) ? 20 : 70;
    p->y = (id < 2) ? 20 : 70;
    
    // Initialisation Bots Textes
    p->is_text_bot = false;
    p->action_list = NULL;
    p->num_actions = 0;
    p->current_action_idx = 0;
    p->lib_handle = NULL;
    p->get_action = NULL;

    // Initialisation Bombe
    p->has_bomb = false;
    p->bomb_x = 0;
    p->bomb_y = 0;
    p->bomb_timer = 0;

    // Initialisation Statuts (Mute/Swap)
    p->status_effect = 'N'; 
    p->status_timer = 0;
    p->swap_owner_id = 0;

    // --- NOUVEAU : Initialisation FORK ---
    p->fork_active = false;
    p->fork_delay = 0;
    p->fork_duration = 0;
    p->fork_x = 0;
    p->fork_y = 0;

    p->fork_has_bomb = false;
    p->fork_bomb_x = 0;
    p->fork_bomb_y = 0;
    p->fork_bomb_timer = 0;

    int len = strlen(path);
    if (len > 4 && strcmp(path + len - 4, ".txt") == 0) {
        // --- CHARGEMENT D'UN FICHIER TEXTE (.txt) ---
        p->is_text_bot = true;
        FILE *f = fopen(path, "r");
        if (!f) {
            fprintf(stderr, "Erreur d'ouverture du fichier texte %s\n", path);
            return false;
        }

        char buffer[2048];
        if (fgets(buffer, sizeof(buffer), f)) {
            int count = 1;
            for(int i = 0; buffer[i]; i++) {
                if(buffer[i] == ',') count++;
            }

            p->action_list = malloc(count * sizeof(char));
            p->num_actions = count;

            char *token = strtok(buffer, ", \n\r");
            int i = 0;
            while (token != NULL && i < count) {
                p->action_list[i++] = parse_action_string(token);
                token = strtok(NULL, ", \n\r");
            }
        }
        fclose(f);
    } else {
        // --- CHARGEMENT D'UNE LIBRAIRIE DYNAMIQUE (.so) ---
        p->lib_handle = dlopen(path, RTLD_LAZY);
        if (!p->lib_handle) {
            fprintf(stderr, "Erreur dlopen (%s): %s\n", path, dlerror());
            return false;
        }

        p->get_action = (char (*)(void))dlsym(p->lib_handle, "get_action");
        char *error = dlerror();
        if (error != NULL) {
            fprintf(stderr, "Erreur dlsym (%s): %s\n", path, error);
            dlclose(p->lib_handle);
            return false;
        }
    }

    return true;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s ./bot1.so ./bot2.txt ...\n", argv[0]);
        return EXIT_FAILURE;
    }

    GameState game = {0};
    game.nb_players = (argc - 1 > 4) ? 4 : argc - 1;

    for (int i = 0; i < game.nb_players; i++) {
        if (!load_player(&game.players[i], argv[i + 1], i)) {
            return EXIT_FAILURE;
        }
    }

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

    bool quit = false;
    SDL_Event event;

    while (!quit && !game.game_over) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) quit = true;
        }

        update_game(&game);
        render_frame(&game, renderer);
        SDL_Delay(16); 
    }

    // =========================================================
    // --- FIN DE LA PARTIE : CALCUL ET AFFICHAGE DES SCORES ---
    // =========================================================
    
    printf("\nFin de partie. Analyse des resultats...\n");
    int scores[4] = {0}; 
    
    // Comptage des cases
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            int owner = game.map[y][x].owner_id;
            if (owner > 0 && owner <= game.nb_players) {
                scores[owner - 1]++;
            }
        }
    }

    int max_score = -1;
    int champion_id = -1;
    SDL_Color champion_color = {255, 255, 255, 255}; // Blanc par defaut

    printf("\n=== RESULTATS GLOBAUX ===\n");
    for (int i = 0; i < game.nb_players; i++) {
        Player *p = &game.players[i];
        
        // Récupération du code RGB
        int r = p->color.r;
        int g = p->color.g;
        int b = p->color.b;

        // Affichage du score dans la couleur du joueur !
        printf("Joueur %d : \033[38;2;%d;%d;%dm %d cases marquees \033[0m\n", p->id, r, g, b, scores[i]);
        
        if (scores[i] > max_score) {
            max_score = scores[i];
            champion_id = p->id;
            champion_color = p->color;
        }
    }

    // Annonce du champion dans sa couleur
    if (champion_id != -1) {
        printf("\n🏆 \033[38;2;%d;%d;%dmLE CHAMPION EST LE JOUEUR %d avec %d cases !\033[0m 🏆\n\n", 
               champion_color.r, champion_color.g, champion_color.b, champion_id, max_score);
    }

    // --- Nettoyage Valgrind ---
    for (int i = 0; i < game.nb_players; i++) {
        if (game.players[i].lib_handle) {
            dlclose(game.players[i].lib_handle);
        }
        if (game.players[i].action_list) {
            free(game.players[i].action_list); // Libère la mémoire du .txt
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}