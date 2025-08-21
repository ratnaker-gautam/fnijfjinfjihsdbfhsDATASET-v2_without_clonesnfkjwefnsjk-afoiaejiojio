//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20
#define LIVE_CELL 'O'
#define DEAD_CELL '.'

void initialize(char board[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) ? LIVE_CELL : DEAD_CELL;
        }
    }
}

void display(char board[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    fflush(stdout);
}

int countNeighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + i;
            int newY = y + j;
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                count += (board[newX][newY] == LIVE_CELL);
            }
        }
    }
    return count;
}

void updateBoard(char board[HEIGHT][WIDTH]) {
    char newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == LIVE_CELL) {
                newBoard[i][j] = (neighbors == 2 || neighbors == 3) ? LIVE_CELL : DEAD_CELL;
            } else {
                newBoard[i][j] = (neighbors == 3) ? LIVE_CELL : DEAD_CELL;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    char board[HEIGHT][WIDTH];
    
    initialize(board);

    while (1) {
        display(board);
        updateBoard(board);
        usleep(200000); // Sleep for 0.2 seconds
    }

    return 0;
}