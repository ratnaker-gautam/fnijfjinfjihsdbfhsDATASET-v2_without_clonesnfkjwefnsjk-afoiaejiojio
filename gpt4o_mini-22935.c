//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define MAX_NUMBER 75
#define BINGO_PATTERN_SIZE 12

typedef struct {
    int numbers[SIZE][SIZE];
    bool marked[SIZE][SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    int col, row, num;
    int used[MAX_NUMBER + 1] = {0}; // To keep track of used numbers

    for (col = 0; col < SIZE; col++) {
        int lower = col * 15 + 1;
        int upper = lower + 14;

        for (row = 0; row < SIZE; row++) {
            do {
                num = (rand() % (upper - lower + 1)) + lower;
            } while (used[num]);

            used[num] = 1;
            card->numbers[row][col] = num;
            card->marked[row][col] = false; // Initially, no numbers are marked
        }
    }
    card->marked[2][2] = true; // Free space in the middle
}

void printBingoCard(BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card->marked[row][col]) {
                printf(" *  ");
            } else {
                printf("%-3d ", card->numbers[row][col]);
            }
        }
        printf("\n");
    }
}

bool checkWin(BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && card->marked[i][2] && card->marked[i][3] && card->marked[i][4]) ||
            (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] && card->marked[3][i] && card->marked[4][i])) {
            return true;
        }
    }
    
    // Check diagonals
    if ((card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4]) ||
        (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] && card->marked[3][1] && card->marked[4][0])) {
        return true;
    }
    
    return false;
}

void markNumber(BingoCard *card, int number) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card->numbers[row][col] == number) {
                card->marked[row][col] = true;
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    BingoCard card;
    int drawnNumber, drawCount = 0;
    bool won = false;

    // Initialize the Bingo card
    initializeBingoCard(&card);

    printf("Welcome to Bingo Simulator!\n");
    printf("Here is your Bingo card:\n");
    printBingoCard(&card);

    while (!won) {
        printf("\nEnter a number between 1 and 75 to mark it (enter -1 to exit): ");
        scanf("%d", &drawnNumber);

        if (drawnNumber == -1) {
            printf("Thank you for playing!\n");
            return 0;
        }

        if (drawnNumber < 1 || drawnNumber > 75) {
            printf("Invalid number. Please try again.\n");
            continue;
        }

        drawCount++;
        markNumber(&card, drawnNumber);
        printf("\nYou have marked the number %d.\n", drawnNumber);
        printBingoCard(&card);

        if (checkWin(&card)) {
            printf("Congratulations! You've won after %d numbers drawn!\n", drawCount);
            won = true;
        }
    }

    return 0;
}