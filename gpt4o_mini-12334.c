//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define NUM_COUNT 75

void initializeBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[NUM_COUNT];
    for (int i = 0; i < NUM_COUNT; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers array
    for (int i = NUM_COUNT - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Fill the card with unique numbers
    int index = 0;
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (col == 2 && row == 2) { // Free space in the center
                card[row][col] = 0; 
            } else {
                card[row][col] = numbers[index++];
            }
        }
    }
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check Rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool win = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }

    // Check Columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool win = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }

    // Check Diagonals
    bool win = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) {
            win = false;
            break;
        }
    }
    if (win) return true;

    win = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][BINGO_SIZE - 1 - i] != 0) {
            win = false;
            break;
        }
    }
    return win;
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number
            }
        }
    }
}

void drawNumber(int *drawnNumber) {
    *drawnNumber = rand() % NUM_COUNT + 1; 
}

int main() {
    srand(time(NULL));

    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    initializeBingoCard(bingoCard);
    printBingoCard(bingoCard);

    char play;
    do {
        int drawnNumber;
        drawNumber(&drawnNumber);
        printf("Drawn Number: %d\n", drawnNumber);
        markNumber(bingoCard, drawnNumber);
        printBingoCard(bingoCard);

        if (checkWin(bingoCard)) {
            printf("Bingo! You've won!\n");
            break;
        }

        printf("Do you want to continue playing? (y/n): ");
        scanf(" %c", &play);
    } while (play == 'y' || play == 'Y');

    printf("Thank you for playing!\n");
    return 0;
}