#ifndef ACTIONS_H
#define ACTIONS_H

// Codes d'actions [cite: 6]
typedef enum {
    ACTION_STILL = 0,
    ACTION_MOVE_L,
    ACTION_MOVE_R,
    ACTION_MOVE_U,
    ACTION_MOVE_D,
    ACTION_DASH_L,
    ACTION_DASH_R,
    ACTION_DASH_U,
    ACTION_DASH_D,
    ACTION_TELEPORT_L,
    ACTION_TELEPORT_R,
    ACTION_TELEPORT_U,
    ACTION_TELEPORT_D
} ActionCode;

// Coûts associés [cite: 6]
#define COST_STILL    1
#define COST_MOVE     1
#define COST_TELEPORT 2
#define COST_DASH     10

#endif