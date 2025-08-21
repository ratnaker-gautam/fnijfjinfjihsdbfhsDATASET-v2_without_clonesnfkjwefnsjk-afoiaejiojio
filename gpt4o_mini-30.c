//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumbers(int *drawnNumbers, int *drawCount);
void displayDrawnNumbers(int *drawnNumbers, int size);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    initializeCard(bingoCard);
    
    int drawnNumbers[75] = {0}; // Maximum of 75 numbered balls in Bingo
    int drawCount = 0;
    bool hasBingo = false;
    
    printf("Welcome to the Bingo Simulator!\n\n");
    printCard(bingoCard);
    
    while (!hasBingo && drawCount < 75) {
        printf("Press ENTER to draw a number...");
        getchar();
        
        drawNumbers(drawnNumbers, &drawCount);
        
        // Mark the drawn number on the Bingo card
        int currentDraw = drawnNumbers[drawCount - 1];
        markNumber(bingoCard, currentDraw);
        
        printf("Drawn Number: %d\n", currentDraw);
        printCard(bingoCard);
        hasBingo = checkBingo(bingoCard);
        
        if (hasBingo) {
            printf("BINGO! You've won!\n");
            break;
        }
    }
    
    if (!hasBingo) {
        printf("All numbers drawn! Better luck next time.\n");
    }
    
    return 0;
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int number;
            bool unique;
            do {
                unique = true;
                number = rand() % 75 + 1; // Bingo numbers are from 1 to 75
                for (int k = 0; k < i; k++)
                    for (int l = 0; l < BINGO_SIZE; l++)
                        if (card[k][l] == number)
                            unique = false;
                for (int k = 0; k < j; k++)
                    if (card[i][k] == number)
                        unique = false;
            } while (!unique);

            card[i][j] = number;
        }
    }
    card[2][2] = 0; // Free space
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" X  "); // Marked number or free space
            } else {
                printf("%-3d ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark it as 0 (marked)
            }
        }
    }
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for Bingo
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

void drawNumbers(int *drawnNumbers, int *drawCount) {
    int number;
    bool unique;
    do {
        unique = true;
        number = rand() % 75 + 1;

        for (int i = 0; i < *drawCount; i++) {
            if (drawnNumbers[i] == number) {
                unique = false;
                break;
            }
        }
    } while (!unique);
    
    drawnNumbers[*drawCount] = number;
    (*drawCount)++;
}

void displayDrawnNumbers(int *drawnNumbers, int size) {
    printf("Drawn Numbers: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", drawnNumbers[i]);
    }
    printf("\n");
}