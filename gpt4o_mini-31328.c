//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct BingoCard {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    int numCount[MAX_NUMBER + 1] = {0}; // To track how many of each number we've added
    srand(time(NULL)); // Seed random number generator

    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % MAX_NUMBER + 1; // Random number between 1 and 75
            } while (numCount[num] > 0 || (row == 2 && col == 2 && num != 0)); // Avoid duplicates and free space in the middle

            card->numbers[row][col] = num;
            numCount[num]++;
            card->marked[row][col] = false; // Unmarked initially
        }
    }
    card->marked[2][2] = true; // Free space in the center
}

void printBingoCard(BingoCard *card) {
    printf("\nYour Bingo Card:\n");
    printf("--------------------\n");
    printf(" B   I   N   G   O \n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marked[row][col]) {
                printf(" *  "); // Marked number
            } else {
                printf("%-3d ", card->numbers[row][col]);
            }
        }
        printf("\n");
    }
    printf("--------------------\n");
}

bool checkBingo(BingoCard *card) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool rowBingo = true;
        bool colBingo = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            rowBingo &= card->marked[i][j];
            colBingo &= card->marked[j][i];
        }
        if (rowBingo || colBingo) return true;
    }

    // Check diagonals for Bingo
    bool diag1Bingo = true, diag2Bingo = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        diag1Bingo &= card->marked[i][i];
        diag2Bingo &= card->marked[i][BINGO_SIZE - 1 - i];
    }
    return diag1Bingo || diag2Bingo;
}

void markNumber(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == number) {
                card->marked[row][col] = true;
            }
        }
    }
}

int main() {
    BingoCard playerCard;
    initializeBingoCard(&playerCard);
    printBingoCard(&playerCard);

    int drawnNumber;
    bool bongo = false;

    printf("Welcome to the Bingo Game!\n");
    printf("Numbers will be drawn randomly, press Enter to draw a number:\n");
    while (!bongo) {
        getchar(); // Wait for user input to draw a number
        drawnNumber = rand() % MAX_NUMBER + 1; // Draw a number
        printf("Drawn Number: %d\n", drawnNumber);
        markNumber(&playerCard, drawnNumber);
        printBingoCard(&playerCard);
        
        if (checkBingo(&playerCard)) {
            printf("BINGO! You've won!\n");
            bongo = true;
        }
    }

    return 0;
}