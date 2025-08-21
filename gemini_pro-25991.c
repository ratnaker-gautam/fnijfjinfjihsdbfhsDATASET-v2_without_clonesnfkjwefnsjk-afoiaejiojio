//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_TILES 16
#define TILE_SIZE 32
#define BOARD_SIZE NUM_TILES * TILE_SIZE

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int score;
} Player;

typedef struct {
    Player players[NUM_PLAYERS];
    int tiles[NUM_TILES];
} State;

void init_state(State *state) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        state->players[i].position.x = rand() % BOARD_SIZE;
        state->players[i].position.y = rand() % BOARD_SIZE;
        state->players[i].score = 0;
    }

    for (int i = 0; i < NUM_TILES; i++) {
        state->tiles[i] = rand() % 10;
    }
}

void draw_state(State *state) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: (%d, %d), score: %d\n", i, state->players[i].position.x, state->players[i].position.y, state->players[i].score);
    }

    for (int i = 0; i < NUM_TILES; i++) {
        printf("Tile %d: %d\n", i, state->tiles[i]);
    }
}

void update_state(State *state) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        state->players[i].position.x += dx * TILE_SIZE;
        state->players[i].position.y += dy * TILE_SIZE;

        if (state->players[i].position.x < 0) {
            state->players[i].position.x = 0;
        } else if (state->players[i].position.x > BOARD_SIZE - TILE_SIZE) {
            state->players[i].position.x = BOARD_SIZE - TILE_SIZE;
        }

        if (state->players[i].position.y < 0) {
            state->players[i].position.y = 0;
        } else if (state->players[i].position.y > BOARD_SIZE - TILE_SIZE) {
            state->players[i].position.y = BOARD_SIZE - TILE_SIZE;
        }

        for (int j = 0; j < NUM_TILES; j++) {
            if (state->players[i].position.x == state->tiles[j] && state->players[i].position.y == state->tiles[j]) {
                state->players[i].score++;
                state->tiles[j] = rand() % 10;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    State state;
    init_state(&state);

    while (true) {
        draw_state(&state);
        update_state(&state);
    }

    return 0;
}