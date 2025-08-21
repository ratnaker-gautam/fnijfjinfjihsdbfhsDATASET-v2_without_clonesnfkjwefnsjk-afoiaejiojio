//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function to initialize the board with random cells
void initialize_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Function to print the board
void print_board(char board[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to count live neighbors for a given cell
int count_neighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int alive_count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the current cell
            int new_x = (x + i + HEIGHT) % HEIGHT; // Wrap around
            int new_y = (y + j + WIDTH) % WIDTH; // Wrap around
            if (board[new_x][new_y] == ALIVE) {
                alive_count++;
            }
        }
    }
    return alive_count;
}

// Function to update the board based on the Game of Life rules
void update_board(char board[HEIGHT][WIDTH]) {
    char new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(board, i, j);
            // Apply the rules of the Game of Life
            if (board[i][j] == ALIVE) {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_board[i][j] = DEAD; // Underpopulation or overpopulation
                } else {
                    new_board[i][j] = ALIVE; // Lives on
                }
            } else {
                if (alive_neighbors == 3) {
                    new_board[i][j] = ALIVE; // Reproduction
                } else {
                    new_board[i][j] = DEAD; // Remains dead
                }
            }
        }
    }
    // Copy new_board to board
    memcpy(board, new_board, sizeof(char) * HEIGHT * WIDTH);
}

int main() {
    char board[HEIGHT][WIDTH];
    srand(time(NULL));

    initialize_board(board);

    while (1) {
        print_board(board);
        update_board(board);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}