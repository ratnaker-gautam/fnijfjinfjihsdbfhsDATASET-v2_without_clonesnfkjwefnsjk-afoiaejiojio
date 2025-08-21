//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N_TOWERS 3
#define N_DISKS 5

typedef struct {
    int num_disks;
    int *disks;
} tower_t;

typedef struct {
    tower_t towers[N_TOWERS];
    int num_moves;
} game_state_t;

game_state_t *create_game_state(void) {
    game_state_t *game_state = malloc(sizeof(game_state_t));
    if (!game_state) {
        fprintf(stderr, "Error: Could not allocate memory for game state.\n");
        return NULL;
    }

    for (int i = 0; i < N_TOWERS; i++) {
        game_state->towers[i].num_disks = 0;
        game_state->towers[i].disks = NULL;
    }

    game_state->num_moves = 0;

    return game_state;
}

void destroy_game_state(game_state_t *game_state) {
    for (int i = 0; i < N_TOWERS; i++) {
        free(game_state->towers[i].disks);
    }

    free(game_state);
}

bool is_valid_move(game_state_t *game_state, int from_tower, int to_tower) {
    if (from_tower < 0 || from_tower >= N_TOWERS) {
        fprintf(stderr, "Error: Invalid from tower index.\n");
        return false;
    }

    if (to_tower < 0 || to_tower >= N_TOWERS) {
        fprintf(stderr, "Error: Invalid to tower index.\n");
        return false;
    }

    if (game_state->towers[from_tower].num_disks == 0) {
        fprintf(stderr, "Error: Cannot move from an empty tower.\n");
        return false;
    }

    if (game_state->towers[to_tower].num_disks > 0 &&
        game_state->towers[from_tower].disks[game_state->towers[from_tower].num_disks - 1] >
            game_state->towers[to_tower].disks[game_state->towers[to_tower].num_disks - 1]) {
        fprintf(stderr, "Error: Cannot move a larger disk onto a smaller disk.\n");
        return false;
    }

    return true;
}

void move_disk(game_state_t *game_state, int from_tower, int to_tower) {
    if (!is_valid_move(game_state, from_tower, to_tower)) {
        return;
    }

    int disk = game_state->towers[from_tower].disks[game_state->towers[from_tower].num_disks - 1];
    game_state->towers[from_tower].disks[game_state->towers[from_tower].num_disks - 1] = 0;
    game_state->towers[from_tower].num_disks--;

    game_state->towers[to_tower].disks[game_state->towers[to_tower].num_disks] = disk;
    game_state->towers[to_tower].num_disks++;

    game_state->num_moves++;
}

void print_game_state(game_state_t *game_state) {
    for (int i = 0; i < N_TOWERS; i++) {
        printf("Tower %d: ", i);
        for (int j = 0; j < game_state->towers[i].num_disks; j++) {
            printf("%d ", game_state->towers[i].disks[j]);
        }
        printf("\n");
    }
    printf("Number of moves: %d\n", game_state->num_moves);
}

int main(void) {
    game_state_t *game_state = create_game_state();
    if (!game_state) {
        return 1;
    }

    // Initialize the towers.
    for (int i = 0; i < N_TOWERS; i++) {
        game_state->towers[i].disks = malloc(sizeof(int) * N_DISKS);
        if (!game_state->towers[i].disks) {
            fprintf(stderr, "Error: Could not allocate memory for tower %d.\n", i);
            destroy_game_state(game_state);
            return 1;
        }

        for (int j = 0; j < N_DISKS; j++) {
            game_state->towers[i].disks[j] = N_DISKS - j;
        }

        game_state->towers[i].num_disks = N_DISKS;
    }

    // Play the game.
    int from_tower, to_tower;
    while (game_state->towers[2].num_disks != N_DISKS) {
        printf("Enter the from tower: ");
        scanf("%d", &from_tower);

        printf("Enter the to tower: ");
        scanf("%d", &to_tower);

        move_disk(game_state, from_tower, to_tower);

        print_game_state(game_state);
    }

    // Destroy the game state.
    destroy_game_state(game_state);

    return 0;
}