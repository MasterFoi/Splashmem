#include "actions.h"

// Un bot qui balaie la grille ligne par ligne de manière optimale
char get_action() {
    static int moves_in_current_line = 0;
    static int moving_right = 1; // 1 = Droite, 0 = Gauche

    moves_in_current_line++;

    // La grille fait 100 cases de large.
    // Au bout de 99 pas, on a fait toute la largeur.
    if (moves_in_current_line == 99) {
        moves_in_current_line = 0;      // On réinitialise le compteur
        moving_right = !moving_right;   // On inverse la direction pour la prochaine ligne
        return ACTION_MOVE_D;           // On descend d'une ligne
    }

    // Déplacement horizontal
    if (moving_right) {
        return ACTION_MOVE_R;
    } else {
        return ACTION_MOVE_L;
    }
}