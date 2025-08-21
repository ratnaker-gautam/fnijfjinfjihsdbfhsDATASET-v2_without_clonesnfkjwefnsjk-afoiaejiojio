//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4

void initializeBoard(int board[SIZE][SIZE], int values[SIZE*SIZE]) {
    // Shuffle values
    for (int i = SIZE * SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Fill the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = values[i * SIZE + j];
        }
    }
}

void printBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%d\t", board[i][j]);
            } else {
                printf("X\t");
            }
        }
        printf("\n");
    }
}

int checkMatch(int board[SIZE][SIZE], int x1, int y1, int x2, int y2) {
    return board[x1][y1] == board[x2][y2];
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    int revealed[SIZE][SIZE] = {0};
    int values[SIZE*SIZE];
    int pairs = 0, turns = 0;

    // Create pairs of numbers
    for (int i = 0; i < SIZE * SIZE; i++) {
        values[i] = i / 2 + 1; // Create pairs from 1 to SIZE*SIZE/2
    }

    initializeBoard(board, values);

    while (pairs < SIZE * SIZE / 2) {
        printBoard(board, revealed);
        int x1, y1, x2, y2;

        printf("Enter first coordinates (row col): ");
        scanf("%d %d", &x1, &y1);
        revealed[x1][y1] = 1;

        printBoard(board, revealed);

        printf("Enter second coordinates (row col): ");
        scanf("%d %d", &x2, &y2);

        revealed[x2][y2] = 1;
        printBoard(board, revealed);
        turns++;

        if (checkMatch(board, x1, y1, x2, y2)) {
            printf("Match found!\n");
            pairs++;
        } else {
            printf("No match. Try again.\n");
            revealed[x1][y1] = 0;
            revealed[x2][y2] = 0;
            printf("Turns: %d\n", turns);
        }
    }

    printf("Congratulations! You've matched all pairs in %d turns.\n", turns);
    return 0;
}