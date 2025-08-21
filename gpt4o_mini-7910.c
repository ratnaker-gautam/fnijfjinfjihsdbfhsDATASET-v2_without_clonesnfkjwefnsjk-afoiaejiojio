//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

// Function prototypes
void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
bool checkForBingo(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE], int number);
void welcomeMessage();
void playGame();

int main() {
    srand(time(NULL));
    welcomeMessage();
    playGame();
    return 0;
}

void welcomeMessage() {
    printf("Welcome to the Peaceful Bingo Simulator!\n");
    printf("Let's enjoy a game of Bingo, a game of chance and joy.\n");
    printf("The goal is to mark the numbers and achieve BINGO!\n");
}

void playGame() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE] = {0};
    int numberDrawn;

    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);

    while (true) {
        printf("Draw a number (1-75) for your Bingo card, or 0 to quit: ");
        scanf("%d", &numberDrawn);

        if (numberDrawn == 0) {
            printf("Thank you for playing! Peace be with you.\n");
            break;
        }

        markNumber(bingoCard, marked, numberDrawn);
        printBingoCard(bingoCard);

        if (checkForBingo(bingoCard, marked)) {
            printf("Congratulations! You have achieved BINGO!\n");
            break;
        }
    }
}

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[75] = {0};
    int count = 0;

    // Populate an array with numbers 1 to 75
    for (int i = 0; i < 75; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers
    for (int i = 0; i < 75; i++) {
        int r = rand() % 75;
        int temp = numbers[i];
        numbers[i] = numbers[r];
        numbers[r] = temp;
    }

    // Fill the Bingo card with the first 25 numbers from the shuffled array
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card[i][j] = numbers[count++];
        }
    }
    
    // Set the center space as free
    card[2][2] = 0;
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nYour Bingo Card:\n");
    printf("-------------------------\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%-3d ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("-------------------------\n");
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                marked[i][j] = true;
            }
        }
    }
}

bool checkForBingo(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (marked[i][0] && marked[i][1] && marked[i][2] && marked[i][3] && marked[i][4]) {
            return true;
        }
    }
    
    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        if (marked[0][j] && marked[1][j] && marked[2][j] && marked[3][j] && marked[4][j]) {
            return true;
        }
    }

    // Check diagonals
    if (marked[0][0] && marked[1][1] && marked[2][2] && marked[3][3] && marked[4][4]) {
        return true;
    }
    if (marked[0][4] && marked[1][3] && marked[2][2] && marked[3][1] && marked[4][0]) {
        return true;
    }

    return false;
}