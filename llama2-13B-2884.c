//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10
#define MAX_PLAYERS 4

typedef struct player {
    int name[20];
    int score[20];
} player_t;

typedef struct game_state {
    player_t players[MAX_PLAYERS];
    int current_player;
    int game_over;
} game_state_t;

void init_game_state(game_state_t *state) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        state->players[i].name[0] = 'A' + i;
        state->players[i].score[0] = 0;
    }
    state->current_player = 0;
    state->game_over = 0;
}

void roll_dice(game_state_t *state) {
    int dice1 = rand() % 6 + 1;
    int dice2 = rand() % 6 + 1;
    state->players[state->current_player].score[state->current_player] =
        dice1 + dice2;
}

void print_score(game_state_t *state) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%c: %d\n", state->players[i].name, state->players[i].score[i]);
    }
}

void switch_player(game_state_t *state) {
    state->current_player = (state->current_player + 1) % MAX_PLAYERS;
}

void game_loop(game_state_t *state) {
    roll_dice(state);
    print_score(state);
    switch_player(state);
    if (state->players[state->current_player].score[state->current_player] == 100) {
        state->game_over = 1;
    }
}

int main() {
    game_state_t state;
    init_game_state(&state);
    for (int i = 0; i < 100; i++) {
        game_loop(&state);
    }
    return 0;
}