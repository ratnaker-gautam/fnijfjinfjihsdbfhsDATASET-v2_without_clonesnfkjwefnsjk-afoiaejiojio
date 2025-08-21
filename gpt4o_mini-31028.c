//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define BINGO_NUMBERS 75

void initializeBingoCard(int card[SIZE][SIZE]) {
    int cols[5][15] = {0};  // 5 columns, each for 15 numbers
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int num;
            do {
                num = rand() % (15) + (j * 15) + 1;  // Generate numbers per column
            } while (cols[j][num - (j * 15) - 1] > 0);  // Check if number is already chosen
            cols[j][num - (j * 15) - 1] = 1;  // Mark number as chosen
            card[i][j] = num;  // Assign number to the bingo card
        }
    }
    card[2][2] = 0;  // Free space
}

void printBingoCard(int card[SIZE][SIZE]) {
    printf("\nYour Bingo Card:\n");
    printf(" B   I   N   G   O \n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0)
                printf(" *  "); // Free space
            else
                printf("%2d  ", card[i][j]);
        }
        printf("\n");
    }
}

void markNumberOnCard(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark the number
            }
        }
    }
}

int checkBingo(int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) || // check rows
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) { // check columns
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

int main() {
    srand(time(NULL)); // Seed for randomness
    int bingoCard[SIZE][SIZE];
    int numberDrawn;
    int drawnNumbers[BINGO_NUMBERS] = {0}; // To keep track of drawn numbers

    initializeBingoCard(bingoCard);
    printBingoCard(bingoCard);

    printf("Thank you for playing Bingo! Let's start drawing some numbers:\n");
    while (1) {
        numberDrawn = rand() % BINGO_NUMBERS + 1; // Draw random numbers from 1 to 75
        if (drawnNumbers[numberDrawn - 1] == 0) { // Check if the number hasn't been drawn
            drawnNumbers[numberDrawn - 1] = 1;
            printf("Number drawn: %2d\n", numberDrawn);
            markNumberOnCard(bingoCard, numberDrawn);
            printBingoCard(bingoCard);
            if (checkBingo(bingoCard)) {
                printf("Congratulations! You've got BINGO!\n");
                break; // Exit the game
            }
        }
        printf("Press enter to draw the next number...\n");
        getchar(); // Wait for user input
    }
    printf("Thank you for playing! Enjoy the rest of your day!\n");
    return 0;
}