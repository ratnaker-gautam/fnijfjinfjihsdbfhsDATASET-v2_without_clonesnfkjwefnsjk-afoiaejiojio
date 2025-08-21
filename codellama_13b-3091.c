//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: systematic
// Game of Life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 80
#define HEIGHT 25
#define ALIVE 1
#define DEAD 0

int main() {
    // Initialize the game board
    int board[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = DEAD;
        }
    }

    // Randomly generate some live cells
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        board[x][y] = ALIVE;
    }

    // Print the initial state of the board
    printf("Initial state:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", board[i][j] == ALIVE ? 'O' : '.');
        }
        printf("\n");
    }

    // Evolve the board according to the Game of Life rules
    for (int i = 0; i < 5; i++) {
        printf("Iteration %d:\n", i + 1);
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                int neighbors = 0;
                for (int m = -1; m <= 1; m++) {
                    for (int n = -1; n <= 1; n++) {
                        if (m == 0 && n == 0) continue;
                        int x = j + m;
                        int y = k + n;
                        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                            neighbors += board[x][y];
                        }
                    }
                }
                if (neighbors < 2 || neighbors > 3) {
                    board[j][k] = DEAD;
                } else if (neighbors == 3) {
                    board[j][k] = ALIVE;
                }
            }
        }
        // Print the updated state of the board
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                printf("%c", board[j][k] == ALIVE ? 'O' : '.');
            }
            printf("\n");
        }
    }

    return 0;
}