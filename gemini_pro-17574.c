//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Define the number of disks
#define NUM_DISKS 5

// Define the towers
#define TOWER_A 1
#define TOWER_B 2
#define TOWER_C 3

// Define the moves
#define MOVE_A_TO_B 1
#define MOVE_A_TO_C 2
#define MOVE_B_TO_A 3
#define MOVE_B_TO_C 4
#define MOVE_C_TO_A 5
#define MOVE_C_TO_B 6

// Define the colors
#define COLOR_RED "\x1b[31m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_BLUE "\x1b[34m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_CYAN "\x1b[36m"
#define COLOR_WHITE "\x1b[37m"
#define COLOR_RESET "\x1b[0m"

// Define the tower data structure
typedef struct tower {
    int num_disks;
    int disks[NUM_DISKS];
} tower;

// Define the game state data structure
typedef struct game_state {
    tower towers[3];
    int num_moves;
} game_state;

// Initialize the game state
game_state game_state_init() {
    game_state game_state;

    // Initialize the towers
    for (int i = 0; i < 3; i++) {
        game_state.towers[i].num_disks = 0;
    }

    // Initialize the disks
    for (int i = 0; i < NUM_DISKS; i++) {
        game_state.towers[0].disks[i] = i + 1;
    }

    // Initialize the number of moves
    game_state.num_moves = 0;

    return game_state;
}

// Print the game state
void game_state_print(game_state game_state) {
    // Print the towers
    for (int i = 0; i < 3; i++) {
        printf("Tower %d: ", i + 1);
        for (int j = 0; j < game_state.towers[i].num_disks; j++) {
            printf("%d ", game_state.towers[i].disks[j]);
        }
        printf("\n");
    }

    // Print the number of moves
    printf("Number of moves: %d\n", game_state.num_moves);
}

// Check if the game state is valid
int game_state_is_valid(game_state game_state) {
    // Check if the number of disks on each tower is valid
    for (int i = 0; i < 3; i++) {
        if (game_state.towers[i].num_disks < 0 || game_state.towers[i].num_disks > NUM_DISKS) {
            return 0;
        }
    }

    // Check if the disks on each tower are in the correct order
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < game_state.towers[i].num_disks; j++) {
            if (game_state.towers[i].disks[j] > game_state.towers[i].disks[j + 1]) {
                return 0;
            }
        }
    }

    return 1;
}

// Make a move
game_state game_state_make_move(game_state game_state, int move) {
    // Check if the move is valid
    if (!game_state_is_valid(game_state)) {
        return game_state;
    }

    // Get the source and destination towers
    int source_tower = (move - 1) / 2 + 1;
    int destination_tower = (move % 2) + 1;

    // Check if the source tower has any disks
    if (game_state.towers[source_tower - 1].num_disks == 0) {
        return game_state;
    }

    // Check if the destination tower has any disks
    if (game_state.towers[destination_tower - 1].num_disks > 0) {
        // Check if the disk on the source tower is smaller than the disk on the destination tower
        if (game_state.towers[source_tower - 1].disks[game_state.towers[source_tower - 1].num_disks - 1] > game_state.towers[destination_tower - 1].disks[game_state.towers[destination_tower - 1].num_disks - 1]) {
            return game_state;
        }
    }

    // Move the disk from the source tower to the destination tower
    game_state.towers[destination_tower - 1].disks[game_state.towers[destination_tower - 1].num_disks] = game_state.towers[source_tower - 1].disks[game_state.towers[source_tower - 1].num_disks - 1];
    game_state.towers[source_tower - 1].num_disks--;
    game_state.towers[destination_tower - 1].num_disks++;

    // Increment the number of moves
    game_state.num_moves++;

    return game_state;
}

// Check if the game state is solved
int game_state_is_solved(game_state game_state) {
    // Check if all the disks are on tower C
    return game_state.towers[2].num_disks == NUM_DISKS;
}

// Solve the game state
game_state game_state_solve(game_state game_state) {
    // Check if the game state is solved
    if (game_state_is_solved(game_state)) {
        return game_state;
    }

    // Try all possible moves
    for (int i = 1; i <= 6; i++) {
        // Make the move
        game_state = game_state_make_move(game_state, i);

        // Check if the move was valid
        if (game_state_is_valid(game_state)) {
            // Solve the game state
            game_state = game_state_solve(game_state);

            // Check if the game state is solved
            if (game_state_is_solved(game_state)) {
                return game_state;
            }
        }
    }

    return game_state;
}

// Print the solution
void game_state_print_solution(game_state game_state) {
    // Print the game state
    game_state_print(game_state);

    // Print the number of moves
    printf("Number of moves: %d\n", game_state.num_moves);
}

int main() {
    // Initialize the game state
    game_state game_state = game_state_init();

    // Solve the game state
    game_state = game_state_solve(game_state);

    // Print the solution
    game_state_print_solution(game_state);

    return 0;
}