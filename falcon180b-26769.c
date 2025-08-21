//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUM_BALLS 75
#define MAX_ROUNDS 10000

// Function to generate a random number between 1 and SIZE
int generateRandomNumber() {
    return rand() % SIZE + 1;
}

// Function to print a bingo card
void printBingoCard(int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a bingo card has won
int checkBingo(int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to mark a number on a bingo card
void markNumber(int card[SIZE][SIZE], int number) {
    int row, col;
    do {
        row = rand() % SIZE;
        col = rand() % SIZE;
    } while (card[row][col]!= 0);
    card[row][col] = number;
}

// Function to simulate a round of bingo
int simulateRound(int card[SIZE][SIZE]) {
    int numBallsDrawn = 0;
    while (numBallsDrawn < NUM_BALLS) {
        int number = generateRandomNumber();
        markNumber(card, number);
        printf("Number %d drawn\n", number);
        numBallsDrawn++;
    }
    return checkBingo(card);
}

int main() {
    srand(time(NULL));

    // Initialize bingo card
    int card[SIZE][SIZE] = {{0}};

    // Simulate multiple rounds of bingo
    int numWins = 0;
    for (int i = 0; i < MAX_ROUNDS; i++) {
        numWins += simulateRound(card);
        printf("\n");
    }

    // Print final bingo card
    printBingoCard(card);

    return 0;
}