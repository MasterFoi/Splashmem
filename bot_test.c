#include "actions.h"

// Cette fonction sera appelée par ton moteur à chaque tour 
char get_action() {
    // Pour le test, on alterne juste entre avancer et sauter
    static int turn = 0;
    turn++;
    
    if (turn % 10 == 0) return ACTION_DASH_R; // Test du coût 10 
    return ACTION_MOVE_L;                     // Test du coût 1 
}