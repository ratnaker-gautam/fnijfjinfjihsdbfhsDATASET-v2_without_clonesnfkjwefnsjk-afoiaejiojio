//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define NUM_CELLS (SIZE * SIZE)

int board[NUM_CELLS];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = rand() % 2;
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i * SIZE + j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    int newBoard[NUM_CELLS];
    int count = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int sum = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int index = (i + k) * SIZE + (j + l);
                    sum += board[index];
                }
            }

            if (board[i * SIZE + j] == 1 && (sum < 2 || sum > 3)) {
                newBoard[count] = 0;
            } else if (board[i * SIZE + j] == 0 && sum == 3) {
                newBoard[count] = 1;
            } else {
                newBoard[count] = board[i * SIZE + j];
            }

            count++;
        }
    }

    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = newBoard[i];
    }
}

int main() {
    initBoard();

    int generation = 0;

    while (1) {
        printBoard();
        printf("Generation %d\n", generation);
        nextGeneration();
        generation++;

        if (generation == 100) {
            break;
        }
    }

    return 0;
}