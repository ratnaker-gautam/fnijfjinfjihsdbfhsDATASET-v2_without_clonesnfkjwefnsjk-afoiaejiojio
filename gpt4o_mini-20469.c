//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Function to initialize the bingo card
void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int colStart[] = {1, 16, 31, 46, 61}; // Starting numbers for each B-I-N-G-O column
    int colEnd[] = {15, 30, 45, 60, 75};   // Ending numbers for each B-I-N-G-O column
    int num;

    for (int col = 0; col < BINGO_SIZE; col++) {
        bool used[MAX_NUMBER + 1] = {false}; // Track numbers that have been used
        for (int row = 0; row < BINGO_SIZE; row++) {
            do {
                num = rand() % (colEnd[col] - colStart[col] + 1) + colStart[col];
            } while (used[num]);
            used[num] = true;
            card[row][col] = num;
        }
    }
    card[2][2] = 0; // Free space in the middle
}

// Function to print the bingo card
void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nB   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  "); // Free space in the middle
            } else {
                printf("%-4d", card[row][col]);
            }
        }
        printf("\n");
    }
}

// Function to mark a number on the bingo card
bool markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number as called
                return true;
            }
        }
    }
    return false;
}

// Function to check for BINGO
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] | card[i][1] | card[i][2] | card[i][3] | card[i][4]) == 0 ||
            (card[0][i] | card[1][i] | card[2][i] | card[3][i] | card[4][i]) == 0) {
            return true;
        }
    }
    // Check diagonals
    if ((card[0][0] | card[1][1] | card[2][2] | card[3][3] | card[4][4]) == 0 ||
        (card[0][4] | card[1][3] | card[2][2] | card[3][1] | card[4][0]) == 0) {
        return true;
    }
    return false;
}

// Main Bingo game function
int main() {
    srand(time(NULL)); // Seed the random number generator
    int card[BINGO_SIZE][BINGO_SIZE];
    int number;
    bool gameOngoing = true;

    initializeCard(card);
    printf("Welcome to Bingo!\n");
    printCard(card);

    while (gameOngoing) {
        printf("Press Enter to draw a number...");
        getchar();
        number = rand() % MAX_NUMBER + 1;
        printf("Drawn Number: %d\n", number);

        if (markNumber(card, number)) {
            printf("You marked the number %d!\n", number);
        } else {
            printf("Number %d is not on your card.\n", number);
        }

        printCard(card);

        if (checkBingo(card)) {
            printf("BINGO! You've won!\n");
            gameOngoing = false;
        }
    }

    printf("Thanks for playing! Goodbye!\n");
    return 0;
}