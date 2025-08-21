//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUMBER + 1] = {0}; // To track called numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        int min = col * 15 + 1; // Start of the range for each column
        int max = min + 15; // End of the range for each column

        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (max - min) + min;
            } while (numbers[num]); // Ensure unique numbers
            numbers[num] = 1; // Mark number as used
            card[row][col] = num; // Place number in card
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%-2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 &&
             card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 &&
             card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }
    
    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 &&
         card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 &&
         card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }
    
    return false;
}

void callNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark as called
                return;
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    int numberCalled;
    bool bingo = false;

    // Generate and print Bingo card
    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);

    // Start calling numbers
    printf("\nCalling numbers...\n");
    while (!bingo) {
        numberCalled = (rand() % MAX_NUMBER) + 1; // Random number between 1-75
        printf("Number called: %d\n", numberCalled);
        callNumber(bingoCard, numberCalled);
        printBingoCard(bingoCard);
        bingo = checkBingo(bingoCard);
        
        if (bingo) {
            printf("Bingo! You've won!\n");
        }
        getchar(); // Wait for user input to continue
    }

    return 0;
}