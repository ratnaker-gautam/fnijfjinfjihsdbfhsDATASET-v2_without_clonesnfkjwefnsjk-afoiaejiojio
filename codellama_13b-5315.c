//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define MAX_NUMBER 75

// Function to generate a random number between 1 and 75
int generateRandomNumber() {
    return rand() % MAX_NUMBER + 1;
}

// Function to print the bingo card
void printBingoCard(int card[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is on the card
int isNumberOnCard(int number, int card[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to mark a number on the card
void markNumberOnCard(int number, int card[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card[i][j] == number) {
                card[i][j] = -1;
            }
        }
    }
}

// Function to check if the player has bingo
int checkBingo(int card[NUM_ROWS][NUM_COLS]) {
    // Check rows
    for (int i = 0; i < NUM_ROWS; i++) {
        int rowSum = 0;
        for (int j = 0; j < NUM_COLS; j++) {
            rowSum += card[i][j];
        }
        if (rowSum == -NUM_COLS) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < NUM_COLS; i++) {
        int colSum = 0;
        for (int j = 0; j < NUM_ROWS; j++) {
            colSum += card[j][i];
        }
        if (colSum == -NUM_ROWS) {
            return 1;
        }
    }

    // Check diagonals
    int diag1Sum = 0;
    int diag2Sum = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        diag1Sum += card[i][i];
        diag2Sum += card[i][NUM_COLS - i - 1];
    }
    if (diag1Sum == -NUM_ROWS || diag2Sum == -NUM_ROWS) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    int card[NUM_ROWS][NUM_COLS];
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card[i][j] = generateRandomNumber();
        }
    }

    printBingoCard(card);

    int number;
    while (1) {
        printf("Enter a number: ");
        scanf("%d", &number);

        if (isNumberOnCard(number, card)) {
            markNumberOnCard(number, card);
            printBingoCard(card);
            if (checkBingo(card)) {
                printf("Bingo!\n");
                break;
            }
        } else {
            printf("That number is not on the card.\n");
        }
    }

    return 0;
}