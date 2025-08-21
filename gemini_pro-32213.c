//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5
#define M 5

// Function to generate a random number between 1 and 6
int rollDice() {
    return (rand() % 6) + 1;
}

// Function to check if a player has won
int checkWin(int table[N][M]) {
    int i, j;

    // Check for rows
    for (i = 0; i < N; i++) {
        int sum = 0;
        for (j = 0; j < M; j++) {
            sum += table[i][j];
        }
        if (sum == (N * M)) {
            return 1;
        }
    }

    // Check for columns
    for (j = 0; j < M; j++) {
        int sum = 0;
        for (i = 0; i < N; i++) {
            sum += table[i][j];
        }
        if (sum == (N * M)) {
            return 1;
        }
    }

    // Check for diagonals
    int sum1 = 0;
    for (i = 0; i < N; i++) {
        sum1 += table[i][i];
    }
    if (sum1 == (N * M)) {
        return 1;
    }

    int sum2 = 0;
    for (i = 0; i < N; i++) {
        sum2 += table[i][N - 1 - i];
    }
    if (sum2 == (N * M)) {
        return 1;
    }

    return 0;
}

// Function to print the table
void printTable(int table[N][M]) {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d\t", table[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the table
    int table[N][M];

    // Fill the table with random numbers
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            table[i][j] = rollDice();
        }
    }

    // Print the table
    printTable(table);

    // Check if a player has won
    int win = checkWin(table);

    // Print the result
    if (win) {
        printf("You win!\n");
    } else {
        printf("You lose!\n");
    }

    return 0;
}