#include "actions.h"
#include <stdlib.h>

/**
 * La fonction get_action est le point d'entrée requis pour le moteur[cite: 47, 48].
 * Elle doit renvoyer un code défini dans actions.h[cite: 49].
 */
char get_action() {
    // Utilisation de variables statiques pour garder un état entre les appels [cite: 35]
    static int step = 0;
    step++;

    // Test du DASH (Coût 10) tous les 20 tours 
    if (step % 20 == 0) {
        return ACTION_DASH_R;
    }

    // Test de la TELEPORTATION (Coût 2) tous les 15 tours 
    if (step % 15 == 0) {
        return ACTION_TELEPORT_D;
    }

    // Par défaut, déplacement simple (Coût 1) 
    // Alterne entre Droite et Bas pour couvrir la grille diagonalement
    if (step % 2 == 0) {
        return ACTION_MOVE_R;
    } else {
        return ACTION_MOVE_D;
    }
}