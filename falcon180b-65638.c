//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100

void initialize(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
}

void display(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration(char board[SIZE][SIZE]) {
    char newBoard[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = 0;
            if (i > 0 && board[i - 1][j] == 1)
                count++;
            if (i < SIZE - 1 && board[i + 1][j] == 1)
                count++;
            if (j > 0 && board[i][j - 1] == 1)
                count++;
            if (j < SIZE - 1 && board[i][j + 1] == 1)
                count++;

            if (board[i][j] == 1) {
                if (count < 2)
                    newBoard[i][j] = 0;
                else if (count > 3)
                    newBoard[i][j] = 0;
                else
                    newBoard[i][j] = 1;
            } else {
                if (count == 3)
                    newBoard[i][j] = 1;
                else
                    newBoard[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(0));
    char board[SIZE][SIZE];
    initialize(board);
    int iterations;
    printf("Enter the number of iterations: ");
    scanf("%d", &iterations);

    for (int i = 0; i < iterations; i++) {
        display(board);
        nextGeneration(board);
        usleep(50000);
    }

    return 0;
}