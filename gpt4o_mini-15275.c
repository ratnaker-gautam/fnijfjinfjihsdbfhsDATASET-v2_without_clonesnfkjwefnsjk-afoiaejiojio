//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

// Defining our quirky cell characters
#define ALIVE 'O'  // An enthusiastic cell that is alive and kicking!
#define DEAD '.'   // A cell that is dreaming of a better life (unfortunately, it's offline)

void initializeBoard(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) ? ALIVE : DEAD; // Randomly populate cells
        }
    }
}

void printBoard(char board[HEIGHT][WIDTH]) {
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int countAliveNeighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Don't count ourselves
            int nx = x + i, ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                if (board[nx][ny] == ALIVE) count++; // Count our friendly neighbors
            }
        }
    }
    return count;
}

void updateBoard(char board[HEIGHT][WIDTH]) {
    char newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countAliveNeighbors(board, i, j);

            // The drama of life:
            // 1. If a cell is alive and has 2 or 3 neighbors, it stays alive.
            // 2. If a cell is dead but has exactly 3 neighbors, it gets a second chance at life!
            // 3. Otherwise, it meets its fate.

            if (board[i][j] == ALIVE) {
                newBoard[i][j] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? ALIVE : DEAD;
            } else {
                newBoard[i][j] = (aliveNeighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    
    // Transfer new lives to the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    char board[HEIGHT][WIDTH];

    srand((unsigned int)time(NULL));
    initializeBoard(board);

    printf("Welcome to the Game of Life! Where cells are alive and dreams come true!\n");
    
    for (int generation = 0; generation < 100; generation++) {
        printBoard(board);
        updateBoard(board);
        usleep(500000); // Let’s give the cells some time to think
    }

    printf("The simulation has ended! Thanks for watching our cellular drama!\n");
    return 0;
}