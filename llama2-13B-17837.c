//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game of Life rules
#define ALIVE 1
#define DEAD 0

// Cell state transition rules
#define TRANSITION(state, neighbors) \
    (((state) == ALIVE && (neighbors) >= 2) || \
     ((state) == DEAD && (neighbors) == 3))

// Game board dimensions
#define WIDTH 100
#define HEIGHT 100

// 2D array to represent game board
int board[WIDTH][HEIGHT];

// Initialize game board with random state
void init_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Update game board based on current state and neighbors
void update_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0 || i + k < 0 || j + l < 0 ||
                            i + k >= WIDTH || j + l >= HEIGHT || board[i + k][j + l] == DEAD) {
                        continue;
                    }
                    neighbors++;
                }
            }
            board[i][j] = TRANSITION(board[i][j], neighbors);
        }
    }
}

// Display game board
void display_board() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (board[i][j] == ALIVE) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // seed random number generator
    init_board();
    for (int i = 0; i < 100; i++) {
        update_board();
        display_board();
    }
    return 0;
}