//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

// Function to initialize the Bingo card with random numbers
void initCard(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card[i][j] = rand() % 15 + 1; // Random number between 1 and 15
        }
    }
}

// Function to print the Bingo card
void printCard(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a row or column is a winner
int checkRowCol(int card[ROWS][COLS], int row, int col) {
    int count = 0;
    for (int i = 0; i < COLS; i++) {
        if (card[row][i] == card[row][col]) {
            count++;
        }
    }
    return count == COLS; // All elements in the row/column are the same
}

// Function to check if the diagonal is a winner
int checkDiagonal(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (card[i][j]!= card[i][j+1]) {
                return 0; // Diagonal is not a winner
            }
        }
    }
    return 1; // Diagonal is a winner
}

// Function to check if the card is a winner
int checkWin(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        if (checkRowCol(card, i, 0)) {
            return 1; // Row is a winner
        }
    }
    for (int i = 0; i < COLS; i++) {
        if (checkRowCol(card, 0, i)) {
            return 1; // Column is a winner
        }
    }
    if (checkDiagonal(card)) {
        return 1; // Diagonal is a winner
    }
    return 0; // Card is not a winner
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    int card[ROWS][COLS];
    initCard(card); // Initialize the Bingo card

    int player_card[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            player_card[i][j] = card[i][j]; // Copy the Bingo card to the player's card
        }
    }

    int num_called = 0;
    while (num_called < 25) { // Call 25 numbers
        int num = rand() % 15 + 1; // Random number between 1 and 15
        printf("Number called: %d\n", num);
        num_called++;

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (player_card[i][j] == num) {
                    player_card[i][j] = -1; // Mark the number as called
                }
            }
        }

        if (checkWin(player_card)) {
            printf("Bingo!\n");
            break;
        }
    }

    return 0;
}