//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

// The number of towers.
#define N_TOWERS 3

// The maximum number of disks.
#define N_DISKS 10

// The minimum number of disks.
#define MIN_N_DISKS 3

// The number of moves to solve the Tower of Hanoi problem.
#define N_MOVES (1 << N_DISKS) - 1

// The initial state of the Tower of Hanoi problem.
#define INITIAL_STATE 0

// The final state of the Tower of Hanoi problem.
#define FINAL_STATE (1 << (N_TOWERS - 1)) - 1

// The number of towers in a state.
#define N_TOWERS_IN_STATE(state) (__builtin_popcount(state) + 1)

// The number of disks on a tower in a state.
#define N_DISKS_ON_TOWER(state, tower) (__builtin_popcount(state & (1 << tower)))

// The tower with the most disks in a state.
#define MAX_TOWER(state) (__builtin_clz(state ^ (state - 1)))

// The tower with the least disks in a state.
#define MIN_TOWER(state) (__builtin_ffs(state) - 1)

// Move a disk from one tower to another.
#define MOVE_DISK(state, from, to) ((state) | (1 << (to)) & ~(1 << (from)))

// Print the state of the Tower of Hanoi problem.
void print_state(int state) {
    for (int i = 0; i < N_TOWERS; i++) {
        for (int j = 0; j < N_DISKS; j++) {
            if ((state >> j) & (1 << i)) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf(" ");
    }
    printf("\n");
}

// Solve the Tower of Hanoi problem.
int solve_tower_of_hanoi(int state) {
    if (state == FINAL_STATE) {
        return 0;
    }

    int min_tower = MIN_TOWER(state);
    int max_tower = MAX_TOWER(state);
    int other_tower = N_TOWERS - 1 - min_tower - max_tower;

    int n_moves = 0;

    if (N_DISKS_ON_TOWER(state, min_tower) > N_DISKS_ON_TOWER(state, other_tower)) {
        n_moves += solve_tower_of_hanoi(MOVE_DISK(state, min_tower, other_tower));
    } else {
        n_moves += solve_tower_of_hanoi(MOVE_DISK(state, other_tower, min_tower));
    }

    n_moves += solve_tower_of_hanoi(MOVE_DISK(state, min_tower, max_tower));

    if (N_DISKS_ON_TOWER(state, min_tower) > N_DISKS_ON_TOWER(state, other_tower)) {
        n_moves += solve_tower_of_hanoi(MOVE_DISK(state, max_tower, other_tower));
    } else {
        n_moves += solve_tower_of_hanoi(MOVE_DISK(state, other_tower, max_tower));
    }

    return n_moves;
}

int main(void) {
    // Generate a random initial state.
    srand(time(NULL));
    int state = rand() % (1 << N_DISKS);

    // Print the initial state.
    printf("Initial state:\n");
    print_state(state);

    // Solve the Tower of Hanoi problem.
    int n_moves = solve_tower_of_hanoi(state);

    // Print the final state.
    printf("Final state:\n");
    print_state(FINAL_STATE);

    // Print the number of moves.
    printf("Number of moves: %d\n", n_moves);

    return 0;
}