//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game board dimensions
#define WIDTH 80
#define HEIGHT 25

// Character codes for display
#define ALIVE_CHAR 'O'
#define DEAD_CHAR ' '

// Count living neighbors for a given cell
int count_neighbors(int x, int y, char board[WIDTH][HEIGHT]) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (x + i < 0 || x + i >= WIDTH || y + j < 0 || y + j >= HEIGHT) {
                continue;
            }
            if (board[x + i][y + j] == ALIVE_CHAR) {
                count++;
            }
        }
    }
    if (board[x][y] == ALIVE_CHAR) {
        count--;
    }
    return count;
}

// Update the game board to the next generation
void update_board(char board[WIDTH][HEIGHT]) {
    char next_board[WIDTH][HEIGHT];

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int neighbors = count_neighbors(x, y, board);

            if (board[x][y] == ALIVE_CHAR) {
                if (neighbors == 2 || neighbors == 3) {
                    next_board[x][y] = ALIVE_CHAR;
                } else {
                    next_board[x][y] = DEAD_CHAR;
                }
            } else {
                if (neighbors == 3) {
                    next_board[x][y] = ALIVE_CHAR;
                } else {
                    next_board[x][y] = DEAD_CHAR;
                }
            }
        }
    }

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            board[x][y] = next_board[x][y];
        }
    }
}

// Display the game board
void display_board(char board[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", board[x][y]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the game board with random values
    srand(time(NULL));
    char board[WIDTH][HEIGHT];
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            board[x][y] = (rand() % 2 == 0) ? ALIVE_CHAR : DEAD_CHAR;
        }
    }

    // Run the game for a number of generations
    int generations = 100;
    for (int i = 0; i < generations; i++) {
        printf("Generation %d\n", i);
        display_board(board);
        update_board(board);
        printf("\n");
    }

    return 0;
}