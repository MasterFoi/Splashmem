#include "actions.h"

// Le Bot Spirale : Il tourne en rond en agrandissant son rayon
char get_action() {
    // Variables statiques pour mémoriser l'état (le bot est aveugle)
    static int direction = 0;      // 0: Droite, 1: Bas, 2: Gauche, 3: Haut
    static int steps_to_take = 1;  // Nombre de pas à faire dans la ligne actuelle
    static int steps_taken = 0;    // Nombre de pas déjà faits
    static int turns = 0;          // Nombre de virages effectués

    char action;

    // 1. Déterminer l'action selon la direction actuelle
    switch(direction) {
        case 0: action = ACTION_MOVE_R; break;
        case 1: action = ACTION_MOVE_D; break;
        case 2: action = ACTION_MOVE_L; break;
        case 3: action = ACTION_MOVE_U; break;
        default: action = ACTION_STILL; break;
    }

    steps_taken++;

    // 2. Vérifier s'il est temps de tourner
    if (steps_taken >= steps_to_take) {
        steps_taken = 0;               // On réinitialise le compteur de pas
        direction = (direction + 1) % 4; // On tourne à 90 degrés (Droite -> Bas -> Gauche -> Haut)
        turns++;

        // La magie de la spirale : on agrandit la taille de la ligne tous les 2 virages
        // Exemple : 1 pas D, 1 pas B, 2 pas G, 2 pas H, 3 pas D, 3 pas B...
        if (turns % 2 == 0) {
            steps_to_take++;
        }
    }

    return action;
}