//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int board[SIZE][SIZE];

void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void gameOfLife() {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int liveNeighbours = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                liveNeighbours++;
            }
            if (i < SIZE - 1 && board[i + 1][j] == 1) {
                liveNeighbours++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                liveNeighbours++;
            }
            if (j < SIZE - 1 && board[i][j + 1] == 1) {
                liveNeighbours++;
            }
            if (i > 0 && j > 0 && board[i - 1][j - 1] == 1) {
                liveNeighbours++;
            }
            if (i > 0 && j < SIZE - 1 && board[i - 1][j + 1] == 1) {
                liveNeighbours++;
            }
            if (i < SIZE - 1 && j > 0 && board[i + 1][j - 1] == 1) {
                liveNeighbours++;
            }
            if (i < SIZE - 1 && j < SIZE - 1 && board[i + 1][j + 1] == 1) {
                liveNeighbours++;
            }
            if (liveNeighbours == 3 || liveNeighbours == 2 && board[i][j] == 1) {
                board[i][j] = 1;
            } else {
                board[i][j] = 0;
            }
            count += liveNeighbours;
        }
    }
    printf("Alive cells: %d\n", count);
}

int main() {
    srand(time(NULL));
    initBoard();
    int choice = 0;
    while (choice!= 3) {
        printBoard();
        printf("Press 1 to play the game\n");
        printf("Press 2 to quit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            gameOfLife();
        }
    }
    return 0;
}