//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5

void initializeBingoCard(int card[SIZE][SIZE]);
void printBingoCard(int card[SIZE][SIZE]);
void markNumber(int card[SIZE][SIZE], int number);
int checkWin(int card[SIZE][SIZE]);
void thankYouMessage();

int main() {
    int bingoCard[SIZE][SIZE];
    int numberCalled, winFlag = 0;
    srand(time(NULL)); // Seed for random number generation

    initializeBingoCard(bingoCard);
    thankYouMessage();

    printf("Your Bingo Card:\n");
    printBingoCard(bingoCard);

    while (!winFlag) {
        printf("\nCalling a number... ");
        numberCalled = rand() % 75 + 1; // Random number between 1 and 75
        printf("Number called: %d\n", numberCalled);
        markNumber(bingoCard, numberCalled);
        
        printf("\nUpdated Bingo Card after number %d:\n", numberCalled);
        printBingoCard(bingoCard);

        winFlag = checkWin(bingoCard);
        
        if (winFlag) {
            printf("\nCongratulations! You've won Bingo!\n");
        }
        
        printf("\nPress Enter to call another number, or type 'exit' to quit.\n");
        char userInput[10];
        fgets(userInput, sizeof(userInput), stdin);
        if (userInput[0] == 'e') {
            break;  // Exit if the user types 'exit'
        }
    }

    printf("Thank you for playing Bingo! Have a great day!\n");
    return 0;
}

void initializeBingoCard(int card[SIZE][SIZE]) {
    int num, i, j, available[75] = {0};

    for (j = 0; j < SIZE; ++j) {
        for (i = 0; i < SIZE; ++i) {
            do {
                num = rand() % 75 + 1;
            } while (available[num - 1] != 0);

            card[i][j] = num;
            available[num - 1] = 1; // Mark this number as used
        }
    }

    card[SIZE / 2][SIZE / 2] = 0; // Free space in center
}

void printBingoCard(int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (card[i][j] == 0) {
                printf(" X "); // Mark the called number
            } else {
                printf("%2d ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void markNumber(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark the number as called
            }
        }
    }
}

int checkWin(int card[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) {
            return 1; // Row win
        }
        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0) {
            return 1; // Column win
        }
    }

    // Check diagonals
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) {
        return 1; // Diagonal win from top-left to bottom-right
    }
    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0) {
        return 1; // Diagonal win from top-right to bottom-left
    }

    return 0; // No win
}

void thankYouMessage() {
    printf("Welcome to the Bingo game! We are so grateful to have you here.\n");
    printf("Please enjoy the game and may luck be on your side!\n");
}