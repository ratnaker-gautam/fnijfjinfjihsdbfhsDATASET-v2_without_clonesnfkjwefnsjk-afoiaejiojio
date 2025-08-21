//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: future-proof
// Future-proof Tower of Hanoi problem example

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of disks
#define NUM_DISKS 3

// Define the tower names
#define TOWER_A "Tower A"
#define TOWER_B "Tower B"
#define TOWER_C "Tower C"

// Define the move types
#define MOVE_TYPE_NORMAL 0
#define MOVE_TYPE_REVERSE 1

// Define the move directions
#define MOVE_DIRECTION_LEFT 0
#define MOVE_DIRECTION_RIGHT 1

// Define the game state
typedef struct {
    // The number of disks on each tower
    int disks[3];

    // The current move type
    int move_type;

    // The current move direction
    int move_direction;

    // The number of moves made
    int num_moves;
} game_state_t;

// Initialize the game state
void init_game_state(game_state_t *game_state) {
    // Set the number of disks on each tower
    game_state->disks[0] = NUM_DISKS;
    game_state->disks[1] = 0;
    game_state->disks[2] = 0;

    // Set the current move type to normal
    game_state->move_type = MOVE_TYPE_NORMAL;

    // Set the current move direction to left
    game_state->move_direction = MOVE_DIRECTION_LEFT;

    // Set the number of moves made to 0
    game_state->num_moves = 0;
}

// Print the game state
void print_game_state(game_state_t *game_state) {
    // Print the towers
    printf("Tower A: ");
    for (int i = 0; i < game_state->disks[0]; i++) {
        printf("O");
    }
    printf("\n");

    printf("Tower B: ");
    for (int i = 0; i < game_state->disks[1]; i++) {
        printf("O");
    }
    printf("\n");

    printf("Tower C: ");
    for (int i = 0; i < game_state->disks[2]; i++) {
        printf("O");
    }
    printf("\n\n");

    // Print the current move type and direction
    printf("Move type: ");
    switch (game_state->move_type) {
        case MOVE_TYPE_NORMAL:
            printf("Normal");
            break;
        case MOVE_TYPE_REVERSE:
            printf("Reverse");
            break;
    }
    printf("\n");

    printf("Move direction: ");
    switch (game_state->move_direction) {
        case MOVE_DIRECTION_LEFT:
            printf("Left");
            break;
        case MOVE_DIRECTION_RIGHT:
            printf("Right");
            break;
    }
    printf("\n\n");

    // Print the number of moves made
    printf("Number of moves made: %d\n\n", game_state->num_moves);
}

// Check if the game is over
int is_game_over(game_state_t *game_state) {
    // The game is over if all of the disks are on tower C
    return game_state->disks[2] == NUM_DISKS;
}

// Make a move
void make_move(game_state_t *game_state) {
    // Get the source tower and destination tower
    int source_tower;
    int destination_tower;
    switch (game_state->move_direction) {
        case MOVE_DIRECTION_LEFT:
            source_tower = game_state->move_type == MOVE_TYPE_NORMAL ? 0 : 2;
            destination_tower = game_state->move_type == MOVE_TYPE_NORMAL ? 1 : 0;
            break;
        case MOVE_DIRECTION_RIGHT:
            source_tower = game_state->move_type == MOVE_TYPE_NORMAL ? 1 : 0;
            destination_tower = game_state->move_type == MOVE_TYPE_NORMAL ? 2 : 1;
            break;
    }

    // Check if the move is valid
    if (game_state->disks[source_tower] == 0 || game_state->disks[destination_tower] > 0 && game_state->disks[source_tower] > game_state->disks[destination_tower]) {
        return;
    }

    // Make the move
    game_state->disks[source_tower]--;
    game_state->disks[destination_tower]++;

    // Increment the number of moves made
    game_state->num_moves++;

    // Reverse the move type if necessary
    if (game_state->move_type == MOVE_TYPE_NORMAL) {
        game_state->move_type = MOVE_TYPE_REVERSE;
    } else {
        game_state->move_type = MOVE_TYPE_NORMAL;
    }

    // Reverse the move direction if necessary
    if (game_state->move_direction == MOVE_DIRECTION_LEFT) {
        game_state->move_direction = MOVE_DIRECTION_RIGHT;
    } else {
        game_state->move_direction = MOVE_DIRECTION_LEFT;
    }
}

// Solve the Tower of Hanoi problem
void solve_tower_of_hanoi(game_state_t *game_state) {
    // Check if the game is over
    if (is_game_over(game_state)) {
        return;
    }

    // Make a move
    make_move(game_state);

    // Solve the Tower of Hanoi problem for the new game state
    solve_tower_of_hanoi(game_state);
}

// Main function
int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Initialize the game state
    game_state_t game_state;
    init_game_state(&game_state);

    // Print the initial game state
    print_game_state(&game_state);

    // Solve the Tower of Hanoi problem
    solve_tower_of_hanoi(&game_state);

    // Print the final game state
    print_game_state(&game_state);

    return 0;
}