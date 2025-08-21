//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75
#define MIN_NUMBER 1

// Function prototypes
void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *drawnNumbers, int *totalDrawn);
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);

int main() {
    int card[BINGO_SIZE][BINGO_SIZE];
    int drawnNumbers[MAX_NUMBER + 1] = {0};
    int totalDrawn = 0;
    char playAgain;

    srand(time(NULL)); // Seed the random number generator

    do {
        initializeCard(card);
        totalDrawn = 0;

        printf("Your Bingo Card:\n");
        printCard(card);

        while (1) {
            drawNumber(drawnNumbers, &totalDrawn);
            printf("Drawn Number: %d\n", drawnNumbers[totalDrawn]);

            // Mark the drawn number on the card
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (card[i][j] == drawnNumbers[totalDrawn]) {
                        card[i][j] = 0; // Mark the number as crossed out
                    }
                }
            }

            printCard(card);

            if (checkBingo(card)) {
                printf("Bingo! You've won!\n");
                break;
            }

            printf("Do you want to continue drawing? (y/n): ");
            scanf(" %c", &playAgain);
            if (playAgain != 'y') {
                break;
            }
        }

        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
    } while (playAgain == 'y');

    printf("Thanks for playing Bingo!\n");
    return 0;
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int columns[BINGO_SIZE][15] = {0};  // 15 possible numbers for each column

    // Populate columns with potential numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int num = 0; num < 15; num++) {
            columns[col][num] = MIN_NUMBER + col * 15 + num;
        }
        // Shuffle column
        for (int i = 0; i < 15; i++) {
            int j = rand() % 15;
            int temp = columns[col][i];
            columns[col][i] = columns[col][j];
            columns[col][j] = temp;
        }
        // Fill card with 5 numbers from each column
        for (int row = 0; row < BINGO_SIZE; row++) {
            card[row][col] = columns[col][row];
        }
    }

    // Set the center square to zero for the free space
    card[2][2] = 0;
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("---------------------\n");
    printf(" B   I   N   G   O\n");
    printf("---------------------\n");

    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  "); // Marked number
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("---------------------\n");
}

void drawNumber(int *drawnNumbers, int *totalDrawn) {
    int number;

    do {
        number = rand() % MAX_NUMBER + MIN_NUMBER;
    } while (drawnNumbers[number] != 0); // Ensure number is unique

    drawnNumbers[number] = 1; // Mark number as drawn
    (*totalDrawn)++;
    drawnNumbers[*totalDrawn] = number;
}

int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                count++;
            }
        }
        if (count == BINGO_SIZE) return 1; // Bingo found in row
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (card[i][j] == 0) {
                count++;
            }
        }
        if (count == BINGO_SIZE) return 1; // Bingo found in column
    }

    // Check diagonals
    int count1 = 0, count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] == 0) count1++;
        if (card[i][BINGO_SIZE - 1 - i] == 0) count2++;
    }
    if (count1 == BINGO_SIZE || count2 == BINGO_SIZE) return 1;

    return 0; // No Bingo
}