//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4

void shuffle(int board[SIZE][SIZE]) {
    int nums[SIZE * SIZE / 2];
    for(int i = 0; i < SIZE * SIZE / 2; i++) {
        nums[i] = i + 1;
    }

    // Shuffle the numbers
    for(int i = SIZE * SIZE / 2 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = nums[i];
        nums[i] = nums[j];
        nums[j] = temp;
    }

    // Place numbers in the board with pairs
    int index = 0;
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            board[i][j] = nums[index / 2];
            index++;
        }
    }

    // Shuffle the board
    for(int i = SIZE * SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = board[i / SIZE][i % SIZE];
        board[i / SIZE][i % SIZE] = board[j / SIZE][j % SIZE];
        board[j / SIZE][j % SIZE] = temp;
    }
}

void displayBoard(int board[SIZE][SIZE], bool revealed[SIZE][SIZE]) {
    printf("\nCurrent Board:\n");
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(revealed[i][j]) {
                printf(" %d ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

bool checkGuess(int board[SIZE][SIZE], int x1, int y1, int x2, int y2) {
    return board[x1][y1] == board[x2][y2];
}

int main() {
    srand(time(NULL));

    int board[SIZE][SIZE];
    bool revealed[SIZE][SIZE] = {{false}};
    int pairsFound = 0;
    int totalPairs = SIZE * SIZE / 2;

    shuffle(board);

    while(pairsFound < totalPairs) {
        displayBoard(board, revealed);

        int x1, y1, x2, y2;

        printf("Select first card (row and column): ");
        scanf("%d %d", &x1, &y1);
        x1--; y1--; // Adjusting for 0-based indexing

        if(revealed[x1][y1]) {
            printf("Card already revealed! Try again.\n");
            continue;
        }

        revealed[x1][y1] = true;
        displayBoard(board, revealed);

        printf("Select second card (row and column): ");
        scanf("%d %d", &x2, &y2);
        x2--; y2--; // Adjusting for 0-based indexing

        if(revealed[x2][y2] || (x1 == x2 && y1 == y2)) {
            printf("Invalid selection! Try again.\n");
            revealed[x1][y1] = false;
            continue;
        }

        revealed[x2][y2] = true;
        displayBoard(board, revealed);

        if(checkGuess(board, x1, y1, x2, y2)) {
            printf("You found a pair: %d!\n", board[x1][y1]);
            pairsFound++;
        } else {
            printf("Not a match. Try again!\n");
            revealed[x1][y1] = false;
            revealed[x2][y2] = false;
        }
    }

    printf("Congratulations! You've matched all pairs!\n");

    return 0;
}