//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD ' '

void initialize_board(char board[HEIGHT][WIDTH]);
void display_board(char board[HEIGHT][WIDTH]);
void update_board(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]);
int count_neighbors(char board[HEIGHT][WIDTH], int x, int y);

int main() {
    char board[HEIGHT][WIDTH];
    char next_board[HEIGHT][WIDTH];

    initialize_board(board);

    while (1) {
        display_board(board);
        update_board(board, next_board);
        
        // Copy next_board to board for the next generation
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                board[y][x] = next_board[y][x];
            }
        }

        // Sleep for a while before updating
        usleep(200000); // 200 milliseconds
        printf("\033[H\033[J"); // Clear the terminal (ANSI escape codes)
    }

    return 0;
}

void initialize_board(char board[HEIGHT][WIDTH]) {
    // Random initialization of the board
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void display_board(char board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(board[y][x]);
        }
        putchar('\n');
    }
}

void update_board(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(current, x, y);
            
            // Apply the rules of Conway's Game of Life
            if (current[y][x] == ALIVE) {
                next[y][x] = (neighbors < 2 || neighbors > 3) ? DEAD : ALIVE;
            } else {
                next[y][x] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
}

int count_neighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int new_x = x + dx;
            int new_y = y + dy;

            // Check boundaries
            if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                if (board[new_y][new_x] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}