//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *drawnNumbers, int *drawCount);
void markCard(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool isNumberDrawn(int *drawnNumbers, int number, int drawCount);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int drawnNumbers[75] = {0};
    int drawCount = 0;
    bool isBingo = false;

    srand(time(NULL)); // Seed random number generator

    initializeCard(bingoCard);

    printf("Your Bingo Card:\n");
    printCard(bingoCard);
    
    while (!isBingo) {
        drawNumber(drawnNumbers, &drawCount);
        printf("Drawn Number: %d\n", drawnNumbers[drawCount - 1]);
        
        markCard(bingoCard, drawnNumbers[drawCount - 1]);
        printf("Updated Bingo Card:\n");
        printCard(bingoCard);
        
        isBingo = checkBingo(bingoCard);
        if (isBingo) {
            printf("BINGO! You won!\n");
            break;
        }
    }
    
    return 0;
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int colStart[] = {1, 16, 31, 46, 61};
    for (int col = 0; col < BINGO_SIZE; col++) {
        int numbers[15] = {0};
        for (int i = 0; i < 15; i++) {
            numbers[i] = colStart[col] + i;
        }
        
        for (int row = 0; row < BINGO_SIZE; row++) {
            int randomIndex = rand() % (15 - row);
            card[row][col] = numbers[randomIndex];
            numbers[randomIndex] = numbers[14 - row]; // Removing the used number
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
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

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }

    // Check diagonals for Bingo
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }

    return false;
}

void drawNumber(int *drawnNumbers, int *drawCount) {
    int number;
    do {
        number = rand() % 75 + 1; // Numbers between 1 and 75
    } while (isNumberDrawn(drawnNumbers, number, *drawCount));
    
    drawnNumbers[(*drawCount)++] = number;
}

void markCard(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark it as drawn
            }
        }
    }
}

bool isNumberDrawn(int *drawnNumbers, int number, int drawCount) {
    for (int i = 0; i < drawCount; i++) {
        if (drawnNumbers[i] == number) {
            return true;
        }
    }
    return false;
}