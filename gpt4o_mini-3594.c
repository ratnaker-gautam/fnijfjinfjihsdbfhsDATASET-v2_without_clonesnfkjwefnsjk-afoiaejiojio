//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
int drawNumber(int drawnNumbers[MAX_NUM + 1]);
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);
void markCard(int card[BINGO_SIZE][BINGO_SIZE], int num);
void resetDrawnNumbers(int drawnNumbers[MAX_NUM + 1]);

int main() {
    int card[BINGO_SIZE][BINGO_SIZE];
    int drawnNumbers[MAX_NUM + 1] = {0};
    int drawnNum, bingo = 0;

    srand(time(NULL)); // Seed random number generator
    initializeCard(card);

    printf("Welcome to Bingo!\n");
    printCard(card);

    while (bingo == 0) {
        drawnNum = drawNumber(drawnNumbers);
        if (drawnNum == 0) {
            printf("All numbers have been drawn. Ending the game.\n");
            break;
        }

        printf("Drawn Number: %d\n", drawnNum);
        markCard(card, drawnNum);
        printCard(card);
        bingo = checkBingo(card);

        if (bingo) {
            printf("Congratulations! You've got BINGO!\n");
            break;
        }
    }

    return 0;
}

// Initialize bingo card with random numbers
void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int nums[MAX_NUM + 1] = {0};
    int row, col, num, lowerBound, upperBound;

    for (col = 0; col < BINGO_SIZE; col++) {
        lowerBound = col * 15 + 1;
        upperBound = lowerBound + 14;

        for (row = 0; row < BINGO_SIZE; row++) {
            do {
                num = rand() % (upperBound - lowerBound + 1) + lowerBound;
            } while (nums[num]);
            nums[num] = 1;
            card[row][col] = num;
        }
    }

    card[2][2] = 0; // Free space in the center
}

// Print the current bingo card
void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nB  I  N  G  O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" * ");
            } else {
                printf("%2d ", card[row][col]);
            }
        }
        printf("\n");
    }
}

// Draw a number and mark it as drawn
int drawNumber(int drawnNumbers[MAX_NUM + 1]) {
    int num;
    int availableNumbers[MAX_NUM + 1] = {0};
    
    for (int i = 1; i <= MAX_NUM; i++) {
        if (!drawnNumbers[i]) {
            availableNumbers[i] = 1;
        }
    }

    int remaining = 0;
    for (int i = 1; i <= MAX_NUM; i++) {
        if (availableNumbers[i]) {
            remaining++;
        }
    }

    if (remaining == 0) {
        return 0; // No numbers left to draw
    }

    do {
        num = rand() % MAX_NUM + 1;
    } while (!availableNumbers[num]);

    drawnNumbers[num] = 1; // Mark as drawn
    return num;
}

// Check if the current card has bingo
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return 1; // Bingo found
        }
    }

    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return 1; // Bingo found
    }

    return 0; // No bingo
}

// Mark the card with the drawn number
void markCard(int card[BINGO_SIZE][BINGO_SIZE], int num) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == num) {
                card[row][col] = 0; // Mark as drawn
            }
        }
    }
}

// Reset the drawn numbers
void resetDrawnNumbers(int drawnNumbers[MAX_NUM + 1]) {
    for (int i = 0; i <= MAX_NUM; i++) {
        drawnNumbers[i] = 0;
    }
}