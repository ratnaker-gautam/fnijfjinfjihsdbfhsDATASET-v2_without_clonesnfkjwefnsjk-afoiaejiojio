//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD ' '

void initialize_board(char board[HEIGHT][WIDTH]);
void print_board(char board[HEIGHT][WIDTH]);
void update_board(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]);
int count_neighbors(char board[HEIGHT][WIDTH], int x, int y);
void copy_board(char source[HEIGHT][WIDTH], char dest[HEIGHT][WIDTH]);
void clear_screen();

int main() {
    char board[HEIGHT][WIDTH];
    char next[HEIGHT][WIDTH];
    
    initialize_board(board);

    while (true) {
        clear_screen();
        print_board(board);
        update_board(board, next);
        copy_board(next, board);
        usleep(200000); // Sleep for 200 milliseconds
    }
    
    return 0;
}

void initialize_board(char board[HEIGHT][WIDTH]) {
    // A random initial configuration
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2 == 0) ? ALIVE : DEAD;
        }
    }
}

void print_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(board[i][j]);
        }
        putchar('\n');
    }
}

void update_board(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(current, i, j);
            if (current[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    next[i][j] = DEAD; // Underpopulation or Overpopulation
                } else {
                    next[i][j] = ALIVE; // Survive
                }
            } else {
                if (neighbors == 3) {
                    next[i][j] = ALIVE; // Reproduction
                } else {
                    next[i][j] = DEAD; // Stay dead
                }
            }
        }
    }
}

int count_neighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                if (board[nx][ny] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void copy_board(char source[HEIGHT][WIDTH], char dest[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dest[i][j] = source[i][j];
        }
    }
}

void clear_screen() {
    // ANSI escape code to clear the terminal screen
    printf("\033[H\033[J");
}