//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[BINGO_SIZE * 15] = {0}; // 15 numbers for each column in bingo (1-15, 16-30, ..., 61-75)
    // Fill the numbers array with appropriate ranges for each column
    for(int i = 0; i < 15; ++i) {
        numbers[i] = i + 1;        // 1-15
        numbers[i + 15] = i + 16;  // 16-30
        numbers[i + 30] = i + 31;  // 31-45
        numbers[i + 45] = i + 46;  // 46-60
        numbers[i + 60] = i + 61;  // 61-75
    }
    
    for(int i = 0; i < BINGO_SIZE; ++i) {
        for(int j = 0; j < BINGO_SIZE; ++j) {
            int randIndex;
            do {
                randIndex = rand() % (15); // Random index for the current column
            } while (numbers[(j * 15) + randIndex] == -1); // Check if we already used this number
            
            card[i][j] = numbers[(j * 15) + randIndex];
            numbers[(j * 15) + randIndex] = -1; // Mark the number as used
        }
    }
    
    // Free the center space
    card[2][2] = 0;
}

void printCard(const int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for(int i = 0; i < BINGO_SIZE; ++i) {
        for(int j = 0; j < BINGO_SIZE; ++j) {
            if (card[i][j] == 0)
                printf(" *  "); // Center free space
            else
                printf("%2d  ", card[i][j]);
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for(int i = 0; i < BINGO_SIZE; ++i) {
        for(int j = 0; j < BINGO_SIZE; ++j) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark the number
            }
        }
    }
}

bool checkWin(const int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for(int i = 0; i < BINGO_SIZE; ++i) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) || // Check row
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) { // Check column
            return true;
        }
    }
    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) || // Left to right
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) { // Right to left
        return true;
    }
    return false;
}

int main() {
    srand(time(NULL));
    int card[BINGO_SIZE][BINGO_SIZE];
    initializeCard(card);
    char playAgain;

    do {
        printf("\nYour Bingo Card:\n");
        printCard(card);

        // Simulate Bingo calling
        int number, rounds = 0;
        while (true) {
            number = (rand() % 75) + 1; // Call a random number
            rounds++;
            printf("Number called: %d\n", number);
            markNumber(card, number);
            if (checkWin(card)) {
                printf("Bingo! You won in %d rounds!\n", rounds);
                break;
            }
        }

        printf("Do you want to play again? (y/n): ");
        getchar(); // Clear newline character from the buffer
        playAgain = getchar();
        if (playAgain == 'y' || playAgain == 'Y') {
            initializeCard(card); // Reinitialize the card for a new game
        }
    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thank you for playing Bingo!\n");
    return 0;
}