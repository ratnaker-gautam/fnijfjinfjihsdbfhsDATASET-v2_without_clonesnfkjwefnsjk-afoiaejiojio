//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5         // Size of a Bingo card
#define NUMBERS 75     // Number of available Bingo numbers

// Function prototypes
void generateBingoCard(int card[SIZE][SIZE]);
void printBingoCard(int card[SIZE][SIZE]);
void drawNumber(int *calledNumbers, int *numCalled);
int checkForBingo(int card[SIZE][SIZE], int calledNumbers[NUMBERS]);

int main() {
    int bingoCard[SIZE][SIZE];
    int calledNumbers[NUMBERS] = {0};
    int numCalled = 0;
    char playAgain;

    srand(time(NULL)); // Seed the random number generator

    do {
        generateBingoCard(bingoCard);
        printf("Your Bingo Card:\n");
        printBingoCard(bingoCard);

        // Game loop to draw numbers until there is a Bingo
        while (1) {
            drawNumber(calledNumbers, &numCalled);
            printf("Called Number: %d\n", numCalled);

            if (checkForBingo(bingoCard, calledNumbers)) {
                printf("Bingo! You won!\n");
                break;
            }

            char response;
            printf("Do you want to continue drawing? (y/n): ");
            scanf(" %c", &response);
            if (response == 'n' || response == 'N') {
                printf("Game over. Thank you for playing!\n");
                return 0;
            }
        }

        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thanks for playing! Goodbye!\n");
    return 0;
}

void generateBingoCard(int card[SIZE][SIZE]) {
    int numbersUsed[NUMBERS] = {0};

    // Fill the Bingo card
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int randNum;
            do {
                randNum = rand() % NUMBERS + 1;
            } while (numbersUsed[randNum - 1]); // Ensure unique numbers
            numbersUsed[randNum - 1] = 1;
            card[i][j] = randNum;
        }
    }
    card[SIZE / 2][SIZE / 2] = 0; // Free space in the center
}

void printBingoCard(int card[SIZE][SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void drawNumber(int *calledNumbers, int *numCalled) {
    int randNum;
    do {
        randNum = rand() % NUMBERS + 1;
    } while (calledNumbers[randNum - 1]); // Ensure unique calls
    calledNumbers[randNum - 1] = 1;
    *numCalled = randNum;
}

int checkForBingo(int card[SIZE][SIZE], int calledNumbers[NUMBERS]) {
    // Check for horizontal and vertical lines
    for (int i = 0; i < SIZE; i++) {
        int rowCount = 0;
        int colCount = 0;
        for (int j = 0; j < SIZE; j++) {
            if (calledNumbers[card[i][j] - 1]) rowCount++;
            if (calledNumbers[card[j][i] - 1]) colCount++;
        }
        if (rowCount == SIZE || colCount == SIZE) {
            return 1; // Bingo!
        }
    }

    // Check for diagonals
    int diagCount1 = 0, diagCount2 = 0;
    for (int i = 0; i < SIZE; i++) {
        if (calledNumbers[card[i][i] - 1]) diagCount1++;
        if (calledNumbers[card[i][SIZE - 1 - i] - 1]) diagCount2++;
    }
    if (diagCount1 == SIZE || diagCount2 == SIZE) {
        return 1; // Bingo!
    }

    return 0; // No Bingo
}