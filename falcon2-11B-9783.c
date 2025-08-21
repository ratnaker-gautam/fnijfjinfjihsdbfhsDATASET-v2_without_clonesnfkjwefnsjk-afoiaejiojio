//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 75
int generateRandomNumber() {
    return (rand() % 75) + 1;
}

// Function to generate a bingo card with 5 numbers
void generateBingoCard(int* card, int size) {
    for (int i = 0; i < size; i++) {
        card[i] = generateRandomNumber();
    }
}

// Function to check if a bingo card has won
int checkBingo(int* card, int size, int winningNumbers[]) {
    for (int i = 0; i < size; i++) {
        if (card[i] == winningNumbers[i]) {
            return 1;
        }
    }
    return 0;
}

// Function to simulate a bingo game
void simulateBingoGame() {
    int winningNumbers[5] = {1, 2, 3, 4, 5};
    int bingoCard[5] = {0};

    // Generate the bingo card
    generateBingoCard(bingoCard, 5);

    // Simulate the drawing of 5 random numbers
    for (int i = 0; i < 5; i++) {
        printf("Drawing number %d...\n", generateRandomNumber());
    }

    // Check if the bingo card has won
    int result = checkBingo(bingoCard, 5, winningNumbers);
    if (result) {
        printf("Congratulations! You won the game!\n");
    } else {
        printf("Sorry, no bingo this time.\n");
    }
}

int main() {
    // Simulate 10 bingo games
    for (int i = 0; i < 10; i++) {
        simulateBingoGame();
    }

    return 0;
}