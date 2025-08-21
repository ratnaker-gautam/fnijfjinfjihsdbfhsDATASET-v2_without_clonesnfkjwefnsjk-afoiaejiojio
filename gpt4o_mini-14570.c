//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    int calledNumbers[MAX_NUMBER + 1] = {0}; // Array to keep track of called numbers
    int callCount = 0;
    int bingo = 0;

    // Seed random number generator
    srand(time(NULL));

    // Generate Bingo card and print it
    generateBingoCard(bingoCard);
    printf("Your Bingo Card:\n");
    printBingoCard(bingoCard);

    // Call numbers until a Bingo is found
    while (!bingo && callCount < MAX_NUMBER) {
        int calledNumber = rand() % MAX_NUMBER + 1; // Random number between 1 and 75
        if (!calledNumbers[calledNumber]) { // Check if number has already been called
            calledNumbers[calledNumber] = 1; // Mark number as called
            printf("Number called: %d\n", calledNumber);
            // Mark the called number in the Bingo card
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (bingoCard[i][j] == calledNumber) {
                        bingoCard[i][j] = -1; // Mark the number on the card with -1
                    }
                }
            }
            bingo = checkBingo(bingoCard);
            callCount++;
        }
    }

    if (bingo) {
        printf("Bingo! You've won after calling %d numbers!\n", callCount);
    } else {
        printf("All numbers called, no Bingo! Try again next time!\n");
    }

    return 0;
}

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int colStart[] = {1, 16, 31, 46, 61}; // Starting range for each column
    int colEnd[] = {15, 30, 45, 60, 75}; // Ending range for each column
    for (int j = 0; j < BINGO_SIZE; j++) {
        int numsInCol[BINGO_SIZE] = {0}; // Temporary array to hold unique numbers for this column
        for (int i = 0; i < BINGO_SIZE; i++) {
            int newNum;
            int unique = 0;
            while (!unique) {
                newNum = rand() % (colEnd[j] - colStart[j] + 1) + colStart[j]; // Random number in range
                unique = 1; // Assume it's unique
                for (int k = 0; k < i; k++) {
                    if (numsInCol[k] == newNum) {
                        unique = 0; // Found a duplicate
                        break;
                    }
                }
            }
            numsInCol[i] = newNum;
            card[i][j] = newNum;
        }
    }
    card[2][2] = -1; // Free space in the middle
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == -1) {
                printf(" *  "); // Mark called numbers with *
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check for horizontal and vertical Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowCount = 0;
        int colCount = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == -1) rowCount++;
            if (card[j][i] == -1) colCount++;
        }
        if (rowCount == BINGO_SIZE || colCount == BINGO_SIZE) {
            return 1; // Bingo found
        }
    }
    // Check for diagonal Bingo
    int diag1Count = 0, diag2Count = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] == -1) diag1Count++;
        if (card[i][BINGO_SIZE - 1 - i] == -1) diag2Count++;
    }
    return (diag1Count == BINGO_SIZE || diag2Count == BINGO_SIZE); // Return 1 if Bingo found
}