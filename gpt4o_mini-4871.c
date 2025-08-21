//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4

void initializeBoard(int board[SIZE][SIZE]) {
    int num = 1;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = 0;

    for (int i = 0; i < SIZE * SIZE / 2; i++) {
        int count = 0;
        while(count < 2) {
            int x = rand() % SIZE;
            int y = rand() % SIZE;
            if (board[x][y] == 0) {
                board[x][y] = num;
                count++;
            }
        }
        num++;
    }
}

void displayBoard(int board[SIZE][SIZE], bool revealed[SIZE][SIZE]) {
    printf("\nCURRENT BOARD\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%2d ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

bool checkMatch(int board[SIZE][SIZE], int firstRow, int firstCol, int secondRow, int secondCol) {
    return board[firstRow][firstCol] == board[secondRow][secondCol];
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    bool revealed[SIZE][SIZE] = {false};
    int firstRow, firstCol, secondRow, secondCol;
    int pairsFound = 0;

    initializeBoard(board);
    int totalPairs = (SIZE * SIZE) / 2;

    while (pairsFound < totalPairs) {
        displayBoard(board, revealed);

        printf("Enter first choice (row col): ");
        scanf("%d %d", &firstRow, &firstCol);
        firstRow--;
        firstCol--;

        if (firstRow < 0 || firstRow >= SIZE || firstCol < 0 || firstCol >= SIZE || revealed[firstRow][firstCol]) {
            printf("Invalid choice, try again.\n");
            continue;
        }

        revealed[firstRow][firstCol] = true;
        displayBoard(board, revealed);

        printf("Enter second choice (row col): ");
        scanf("%d %d", &secondRow, &secondCol);
        secondRow--;
        secondCol--;

        if (secondRow < 0 || secondRow >= SIZE || secondCol < 0 || secondCol >= SIZE || revealed[secondRow][secondCol]) {
            printf("Invalid choice, try again.\n");
            revealed[firstRow][firstCol] = false; // Hide the first guess
            continue;
        }

        revealed[secondRow][secondCol] = true;
        displayBoard(board, revealed);

        if (checkMatch(board, firstRow, firstCol, secondRow, secondCol)) {
            printf("It's a match!\n");
            pairsFound++;
        } else {
            printf("Not a match. Try again!\n");
            revealed[firstRow][firstCol] = false; // Hide the first guess
            revealed[secondRow][secondCol] = false; // Hide the second guess
        }
    }

    printf("Congratulations! You've found all pairs!\n");
    return 0;
}