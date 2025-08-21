//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30

int board[HEIGHT][WIDTH];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbours = 0;
            if (i > 0 && board[i-1][j]) {
                aliveNeighbours++;
            }
            if (i < HEIGHT-1 && board[i+1][j]) {
                aliveNeighbours++;
            }
            if (j > 0 && board[i][j-1]) {
                aliveNeighbours++;
            }
            if (j < WIDTH-1 && board[i][j+1]) {
                aliveNeighbours++;
            }
            if (aliveNeighbours == 3 || aliveNeighbours == 2 && board[i][j] == 1) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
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
    initBoard();
    int running = 1;
    while (running) {
        printBoard();
        nextGeneration();
        printf("\nPress any key to continue or 'q' to quit\n");
        char input;
        scanf(" %c", &input);
        if (input == 'q') {
            running = 0;
        }
    }
    return 0;
}