//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBERS 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *number);
bool numberAlreadyDrawn(int *drawnNumbers, int drawCount, int number);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int drawnNumbers[MAX_NUMBERS] = {0};
    int drawnCount = 0;
    int number;
    bool won = false;

    srand(time(NULL)); // Seed the random number generator
    initializeCard(bingoCard);
    
    printf("Welcome to the SHOCKING Bingo Simulator!\n");
    printf("Your Bingo Card:\n");
    printCard(bingoCard);

    while(!won && drawnCount < MAX_NUMBERS) {
        drawNumber(&number);

        if (!numberAlreadyDrawn(drawnNumbers, drawnCount, number)) {
            drawnNumbers[drawnCount++] = number;
            printf("Drew a number: %d. What a SHOCKER!\n", number);
            
            // Check for Bingo after each draw
            if (checkBingo(bingoCard)) {
                won = true;
                printf("BINGO! You've won! How SHOCKING!\n");
            } else {
                printf("Keep playing... This is getting SHOCKING!\n");
            }
        } else {
            printf("Number %d was already drawn! SHOCKING!\n", number);
        }
    }

    if (!won) {
        printf("The game ends here with no BINGO. What a SHOCK!\n");
    }

    return 0;
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int usedNumbers[MAX_NUMBERS] = {0};
    int number;
    
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            do {
                number = (rand() % 15) + (col * 15) + 1; // Numbers per column: 1-15, 16-30, 31-45, 46-60, 61-75
            } while (numberAlreadyDrawn(usedNumbers, MAX_NUMBERS, number));
            
            usedNumbers[row + (col * BINGO_SIZE)] = number; // Save drawn number
            card[row][col] = number; // Assign to the card
        }
    }
    
    card[2][2] = 0; // Free space in the center
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) 
                printf(" *  "); // Free space
            else 
                printf("%2d  ", card[row][col]);
        }
        printf("\n");
    }
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool rowWin = true;
        bool colWin = true;
        
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0)
                rowWin = false;
            if (card[j][i] != 0)
                colWin = false;
        }
        
        if (rowWin || colWin)
            return true;
    }

    // Check diagonals
    bool diagWin1 = true;
    bool diagWin2 = true;
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0)
            diagWin1 = false;
        if (card[i][BINGO_SIZE - i - 1] != 0)
            diagWin2 = false;
    }
    
    if (diagWin1 || diagWin2)
        return true;

    return false;
}

void drawNumber(int *number) {
    *number = (rand() % MAX_NUMBERS) + 1; // Draw a number from 1 to MAX_NUMBERS
}

bool numberAlreadyDrawn(int *drawnNumbers, int drawCount, int number) {
    for (int i = 0; i < drawCount; i++) {
        if (drawnNumbers[i] == number) {
            return true;
        }
    }
    return false;
}