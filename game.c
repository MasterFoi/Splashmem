#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "game_structs.h"
#include "actions.h"

static inline int safe_wrap(int val) {
    int res = val % GRID_SIZE;
    if (res < 0) res += GRID_SIZE;
    return res;
}

/*
 * Ennemi le plus proche vu depuis une position donnée.
 * Utile pour que le clone puisse cibler depuis sa propre position.
 */
static int get_closest_enemy_from(GameState *game, int p_idx, int sx, int sy) {
    int best_enemy = -1;
    int min_dist_sq = 999999;

    for (int i = 0; i < game->nb_players; i++) {
        if (i == p_idx || game->players[i].credits <= 0) {
            continue;
        }

        Player *enemy = &game->players[i];

        int dx = abs(sx - enemy->x);
        int dy = abs(sy - enemy->y);

        if (dx > GRID_SIZE / 2) dx = GRID_SIZE - dx;
        if (dy > GRID_SIZE / 2) dy = GRID_SIZE - dy;

        int dist_sq = dx * dx + dy * dy;
        if (dist_sq < min_dist_sq) {
            min_dist_sq = dist_sq;
            best_enemy = i;
        }
    }

    return best_enemy;
}

int get_closest_enemy(GameState *game, int p_idx) {
    Player *p = &game->players[p_idx];
    return get_closest_enemy_from(game, p_idx, p->x, p->y);
}

/*
 * Déplace soit le joueur original (is_clone = false), soit son clone (is_clone = true)
 */
void move_player(GameState *game, int p_idx, int dx, int dy, bool is_clone) {
    Player *p = &game->players[p_idx];

    int *x = is_clone ? &p->fork_x : &p->x;
    int *y = is_clone ? &p->fork_y : &p->y;

    *x = safe_wrap(*x + dx);
    *y = safe_wrap(*y + dy);

    if (p->status_effect == 'M') {
        game->map[*y][*x].owner_id = 0;
    } else if (p->status_effect == 'S') {
        game->map[*y][*x].owner_id = p->swap_owner_id;
    } else {
        game->map[*y][*x].owner_id = p->id;
    }
}

static void explode_bomb(GameState *game, int owner_id, int bx, int by) {
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int tx = safe_wrap(bx + dx);
            int ty = safe_wrap(by + dy);
            game->map[ty][tx].owner_id = owner_id;
        }
    }
}

/*
 * Exécute une action soit pour le joueur original, soit pour son clone.
 * pay_cost = true  -> seul l'original paie.
 * pay_cost = false -> le clone rejoue l'action gratuitement.
 */
static bool apply_action_for_actor(GameState *game, int p_idx, char action, bool is_clone, bool pay_cost) {
    Player *p = &game->players[p_idx];
    int cost_mult = p->fork_active ? 2 : 1;

    int *ax = is_clone ? &p->fork_x : &p->x;
    int *ay = is_clone ? &p->fork_y : &p->y;

    switch (action) {
        case ACTION_MOVE_L:
            if (!pay_cost || p->credits >= COST_MOVE * cost_mult) {
                if (pay_cost) p->credits -= COST_MOVE * cost_mult;
                move_player(game, p_idx, -1, 0, is_clone);
                return true;
            }
            break;

        case ACTION_MOVE_R:
            if (!pay_cost || p->credits >= COST_MOVE * cost_mult) {
                if (pay_cost) p->credits -= COST_MOVE * cost_mult;
                move_player(game, p_idx, 1, 0, is_clone);
                return true;
            }
            break;

        case ACTION_MOVE_U:
            if (!pay_cost || p->credits >= COST_MOVE * cost_mult) {
                if (pay_cost) p->credits -= COST_MOVE * cost_mult;
                move_player(game, p_idx, 0, -1, is_clone);
                return true;
            }
            break;

        case ACTION_MOVE_D:
            if (!pay_cost || p->credits >= COST_MOVE * cost_mult) {
                if (pay_cost) p->credits -= COST_MOVE * cost_mult;
                move_player(game, p_idx, 0, 1, is_clone);
                return true;
            }
            break;

        case ACTION_TELEPORT_L:
            if (!pay_cost || p->credits >= COST_TELEPORT * cost_mult) {
                if (pay_cost) p->credits -= COST_TELEPORT * cost_mult;
                move_player(game, p_idx, -8, 0, is_clone);
                return true;
            }
            break;

        case ACTION_TELEPORT_R:
            if (!pay_cost || p->credits >= COST_TELEPORT * cost_mult) {
                if (pay_cost) p->credits -= COST_TELEPORT * cost_mult;
                move_player(game, p_idx, 8, 0, is_clone);
                return true;
            }
            break;

        case ACTION_TELEPORT_U:
            if (!pay_cost || p->credits >= COST_TELEPORT * cost_mult) {
                if (pay_cost) p->credits -= COST_TELEPORT * cost_mult;
                move_player(game, p_idx, 0, -8, is_clone);
                return true;
            }
            break;

        case ACTION_TELEPORT_D:
            if (!pay_cost || p->credits >= COST_TELEPORT * cost_mult) {
                if (pay_cost) p->credits -= COST_TELEPORT * cost_mult;
                move_player(game, p_idx, 0, 8, is_clone);
                return true;
            }
            break;

        case ACTION_DASH_L:
            if (!pay_cost || p->credits >= COST_DASH * cost_mult) {
                if (pay_cost) p->credits -= COST_DASH * cost_mult;
                for (int i = 0; i < 8; i++) {
                    move_player(game, p_idx, -1, 0, is_clone);
                }
                return true;
            }
            break;

        case ACTION_DASH_R:
            if (!pay_cost || p->credits >= COST_DASH * cost_mult) {
                if (pay_cost) p->credits -= COST_DASH * cost_mult;
                for (int i = 0; i < 8; i++) {
                    move_player(game, p_idx, 1, 0, is_clone);
                }
                return true;
            }
            break;

        case ACTION_DASH_U:
            if (!pay_cost || p->credits >= COST_DASH * cost_mult) {
                if (pay_cost) p->credits -= COST_DASH * cost_mult;
                for (int i = 0; i < 8; i++) {
                    move_player(game, p_idx, 0, -1, is_clone);
                }
                return true;
            }
            break;

        case ACTION_DASH_D:
            if (!pay_cost || p->credits >= COST_DASH * cost_mult) {
                if (pay_cost) p->credits -= COST_DASH * cost_mult;
                for (int i = 0; i < 8; i++) {
                    move_player(game, p_idx, 0, 1, is_clone);
                }
                return true;
            }
            break;

        case ACTION_BOMB:
            if (!pay_cost || p->credits >= COST_BOMB * cost_mult) {
                if (is_clone) {
                    if (!p->fork_has_bomb) {
                        if (pay_cost) p->credits -= COST_BOMB * cost_mult;
                        p->fork_has_bomb = true;
                        p->fork_bomb_x = *ax;
                        p->fork_bomb_y = *ay;
                        p->fork_bomb_timer = 5;
                        return true;
                    }
                } else {
                    if (!p->has_bomb) {
                        if (pay_cost) p->credits -= COST_BOMB * cost_mult;
                        p->has_bomb = true;
                        p->bomb_x = *ax;
                        p->bomb_y = *ay;
                        p->bomb_timer = 5;
                        return true;
                    }
                }
            }
            break;

        case ACTION_CLEAN:
            if (!pay_cost || p->credits >= COST_CLEAN * cost_mult) {
                if (pay_cost) p->credits -= COST_CLEAN * cost_mult;
                for (int dy = -3; dy <= 3; dy++) {
                    for (int dx = -3; dx <= 3; dx++) {
                        game->map[safe_wrap(*ay + dy)][safe_wrap(*ax + dx)].owner_id = 0;
                    }
                }
                return true;
            }
            break;

        case ACTION_MUTE:
            if (!pay_cost || p->credits >= COST_MUTE * cost_mult) {
                if (pay_cost) p->credits -= COST_MUTE * cost_mult;
                int target = get_closest_enemy_from(game, p_idx, *ax, *ay);
                if (target != -1) {
                    game->players[target].status_effect = 'M';
                    game->players[target].status_timer = 10;
                }
                return true;
            }
            break;

        case ACTION_SWAP:
            if (!pay_cost || p->credits >= COST_SWAP * cost_mult) {
                if (pay_cost) p->credits -= COST_SWAP * cost_mult;
                int target = get_closest_enemy_from(game, p_idx, *ax, *ay);
                if (target != -1) {
                    game->players[target].status_effect = 'S';
                    game->players[target].status_timer = 5;
                    game->players[target].swap_owner_id = p->id;
                }
                return true;
            }
            break;

        case ACTION_FORK:
            /*
             * Le clone rejoue l'action, mais ne crée pas de sous-clone.
             * On considère donc l'action comme consommée sans effet.
             */
            if (is_clone) {
                return true;
            }
            if (!p->fork_active && p->fork_delay <= 0 && p->credits > 0) {
                p->fork_delay = 5;
                p->fork_duration = 20;
                p->fork_x = p->x;
                p->fork_y = p->y;
                p->fork_has_bomb = false;
                p->fork_bomb_x = 0;
                p->fork_bomb_y = 0;
                p->fork_bomb_timer = 0;
                return true;
            }
            break;

        case ACTION_STILL:
            if (!pay_cost || p->credits >= COST_STILL * cost_mult) {
                if (pay_cost) p->credits -= COST_STILL * cost_mult;
                return true;
            }
            break;

        default:
            break;
    }

    return false;
}

bool handle_action(GameState *game, int p_idx, char action) {
    Player *p = &game->players[p_idx];

    bool ok = apply_action_for_actor(game, p_idx, action, false, true);

    if (ok && p->fork_active) {
        (void)apply_action_for_actor(game, p_idx, action, true, false);
    }

    return ok;
}

void update_game(GameState *game) {
    bool anyone_has_credits = false;

    /* 1. Gestion des timers */
    for (int i = 0; i < game->nb_players; i++) {
        Player *p = &game->players[i];

        if (p->has_bomb) {
            p->bomb_timer--;
            if (p->bomb_timer <= 0) {
                explode_bomb(game, p->id, p->bomb_x, p->bomb_y);
                p->has_bomb = false;
            }
        }

        if (p->fork_has_bomb) {
            p->fork_bomb_timer--;
            if (p->fork_bomb_timer <= 0) {
                explode_bomb(game, p->id, p->fork_bomb_x, p->fork_bomb_y);
                p->fork_has_bomb = false;
            }
        }

        if (p->status_timer > 0) {
            p->status_timer--;
            if (p->status_timer <= 0) {
                p->status_effect = 'N';
            }
        }

        if (p->fork_delay > 0) {
            p->fork_delay--;
            if (p->fork_delay <= 0) {
                p->fork_active = true;
            }
        } else if (p->fork_active) {
            p->fork_duration--;
            if (p->fork_duration <= 0) {
                p->fork_active = false;
                p->fork_has_bomb = false;
                p->fork_bomb_timer = 0;
            }
        }
    }

    /* 2. Boucle normale des actions */
    for (int i = 0; i < game->nb_players; i++) {
        Player *p = &game->players[i];

        if (p->credits > 0) {
            anyone_has_credits = true;
            char action = ACTION_STILL;

            if (p->is_text_bot) {
                if (p->num_actions > 0) {
                    action = p->action_list[p->current_action_idx];
                    p->current_action_idx = (p->current_action_idx + 1) % p->num_actions;
                }
            } else if (p->get_action != NULL) {
                action = p->get_action();
            }

            bool action_done = handle_action(game, i, action);

            if (!action_done && p->credits >= COST_STILL) {
                p->credits -= COST_STILL;
            }
        } else {
            p->is_active = false;
        }
    }

    if (!anyone_has_credits) {
        game->game_over = true;
    }
}