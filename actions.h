#ifndef ACTIONS_H
#define ACTIONS_H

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
    ACTION_TELEPORT_D,
    ACTION_BOMB,       // 13
    ACTION_FORK,       // 14
    ACTION_CLEAN,      // 15
    ACTION_MUTE,       // 16
    ACTION_SWAP,       // 17
    ACTION_NUMBER
} ActionCode;

#define COST_STILL    1
#define COST_MOVE     1
#define COST_TELEPORT 2
#define COST_DASH     10
#define COST_BOMB     9

#define COST_CLEAN    40
#define COST_MUTE     30
#define COST_SWAP     35

#endif