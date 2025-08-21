//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define BINGO_NUMBERS 75

void generateCard(int card[SIZE][SIZE]);
void printCard(int card[SIZE][SIZE]);
void markNumber(int card[SIZE][SIZE], int number);
bool checkBingo(int card[SIZE][SIZE]);
void drawNumber(int *drawnNumbers, int *drawCount);
void playBingo();

int main() {
    printf("Welcome to the C Bingo Simulator!\n");
    printf("Get ready to enjoy a thrilling game of Bingo!\n\n");
    playBingo();
    return 0;
}

void playBingo() {
    int card[SIZE][SIZE] = {0};
    int drawnNumbers[BINGO_NUMBERS] = {0};
    int drawCount = 0;
    bool bingo = false;

    generateCard(card);
    printf("Here is your Bingo card!\n");
    printCard(card);
    
    while (!bingo) {
        drawNumber(drawnNumbers, &drawCount);
        printf("A new number has been drawn!\n");
        printf("You've drawn: %d\n", drawnNumbers[drawCount - 1]);
        markNumber(card, drawnNumbers[drawCount - 1]);
        printCard(card);
        
        bingo = checkBingo(card);
        if (bingo) {
            printf("BINGO!!! You've won the game!!!\n");
            break;
        }
    }
}

void generateCard(int card[SIZE][SIZE]) {
    srand(time(NULL));
    int num;
    bool numberExists;

    // Generate Bingo card with unique numbers
    for (int col = 0; col < SIZE; col++) {
        for (int row = 0; row < SIZE; row++) {
            numberExists = true;
            while (numberExists) {
                num = (rand() % 15) + (col * 15 + 1); // Generate numbers within each column range
                numberExists = false;

                // Check for uniqueness in the column
                for (int k = 0; k < row; k++) {
                    if (card[k][col] == num) {
                        numberExists = true;
                        break;
                    }
                }
            }
            card[row][col] = num;
        }
    }
    card[SIZE/2][SIZE/2] = 0; // Free space in the middle
}

void printCard(int card[SIZE][SIZE]) {
    printf("\n-------------------------\n");
    printf("|   B   |   I   |   N   |   G   |   O   |\n");
    printf("-------------------------\n");
    for (int row = 0; row < SIZE; row++) {
        printf("|");
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == 0) {
                printf("  *   |"); // Marked space
            } else {
                printf(" %2d  |", card[row][col]);
            }
        }
        printf("\n-------------------------\n");
    }
}

void markNumber(int card[SIZE][SIZE], int number) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number as found
            }
        }
    }
}

bool checkBingo(int card[SIZE][SIZE]) {
    // Check rows and columns for Bingo
    for (int i = 0; i < SIZE; i++) {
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
    bool alreadyDrawn;
    do {
        alreadyDrawn = false;
        number = rand() % BINGO_NUMBERS + 1;

        for (int i = 0; i < *drawCount; i++) {
            if (drawnNumbers[i] == number) {
                alreadyDrawn = true;
                break;
            }
        }
    } while (alreadyDrawn);
    
    drawnNumbers[(*drawCount)++] = number; // Store the drawn number
}