//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to store the game state
typedef struct {
    int x, y; // Position of the snake
    int dir; // Direction of the snake
    int length; // Length of the snake
    char food[HEIGHT][WIDTH]; // Food position
} game_state_t;

// Function to print the game board
void print_board(game_state_t *state) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (state->food[i][j] == 1) {
                printf("O");
            } else if (state->food[i][j] == 0) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to move the snake
void move_snake(game_state_t *state, int dir) {
    int new_x, new_y;
    switch (dir) {
        case 1: // Up
            new_y = state->y - 1;
            break;
        case 2: // Down
            new_y = state->y + 1;
            break;
        case 3: // Left
            new_x = state->x - 1;
            break;
        case 4: // Right
            new_x = state->x + 1;
            break;
        default:
            return; // Invalid direction
    }
    if (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT) {
        return; // Out of bounds
    }
    state->x = new_x;
    state->y = new_y;
}

// Function to handle user input
void handle_input(game_state_t *state, int *dir) {
    int key;
    printf("Enter a direction (1-4): ");
    scanf("%d", &key);
    *dir = key - 1; // 1-4 corresponds to up, down, left, right
    move_snake(state, *dir);
}

// Main game loop
int main() {
    game_state_t state;
    int dir = 0;

    // Initialize game board and snake position
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            state.food[i][j] = 0; // Initialize food as empty space
        }
    }
    state.x = WIDTH / 2;
    state.y = HEIGHT / 2;
    state.dir = 1; // Initialize direction as up
    state.length = 1; // Initialize snake length as 1

    while (1) {
        // Print game board and snake position
        print_board(&state);

        // Handle user input
        handle_input(&state, &dir);

        // Update snake position and check for collisions
        move_snake(&state, dir);
        if (state.x < 0 || state.x >= WIDTH || state.y < 0 || state.y >= HEIGHT) {
            printf("Game Over! You hit the border.\n");
            break;
        }
        if (state.food[state.y][state.x] == 1) {
            printf("You ate the food! Your score is %d\n", state.length);
            state.length++; // Increment snake length
            state.x = WIDTH / 2;
            state.y = HEIGHT / 2;
            state.dir = 1; // Reset snake direction
        }
    }

    return 0;
}