//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int number, col;
    int numCount[MAX_NUM + 1] = {0};

    for (col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            do {
                number = (rand() % 15) + (col * 15 + 1);
            } while (numCount[number] > 0);
            card[row][col] = number;
            numCount[number] = 1;
        }
    }
    card[2][2] = 0; // Free space
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%-3d ", card[row][col]);
            }
        }
        printf("\n");
    }
}

int checkWinner(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        int win = 1;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0) {
                win = 0;
                break;
            }
        }
        if (win) return 1;
    }

    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        int win = 1;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0) {
                win = 0;
                break;
            }
        }
        if (win) return 1;
    }

    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return 1;
    }

    return 0; // No winner found
}

void callNumber(int *calledNumbers, int *numCount) {
    int number;
    do {
        number = rand() % MAX_NUM + 1;
    } while (calledNumbers[number]);
    
    calledNumbers[number] = 1;
    numCount[0]++;
    printf("Number called: %d\n", number);
}

void markCard(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number as called
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int calledNumbers[MAX_NUM + 1] = {0};
    int numCount[1] = {0};

    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);

    while (1) {
        callNumber(calledNumbers, numCount);
        markCard(bingoCard, numCount[0]);
        printBingoCard(bingoCard);

        if (checkWinner(bingoCard)) {
            printf("Bingo! You've won!\n");
            break;
        }
        if (numCount[0] >= MAX_NUM) {
            printf("No more numbers to call. Game over.\n");
            break;
        }
    }

    return 0;
}