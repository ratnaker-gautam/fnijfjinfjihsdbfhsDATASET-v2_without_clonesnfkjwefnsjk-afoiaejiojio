//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

// Function declarations
void fillCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
int checkWin(int card[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int num);
void drawNumber(int *drawnNumbers, int count);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int drawnNumbers[MAX_NUM] = {0};
    char playAgain;

    srand(time(NULL)); // Seed the random number generator

    do {
        // Fill the Bingo card
        fillCard(bingoCard);
        
        // Print the Bingo card
        printf("Your Bingo Card:\n");
        printCard(bingoCard);

        // Bingo game loop
        while (1) {
            drawNumber(drawnNumbers, MAX_NUM);

            // Ask the user to mark the number on their card
            printf("Enter the number you wish to mark (or 0 to stop): ");
            int userInput;
            scanf("%d", &userInput);

            if (userInput == 0) {
                printf("Exiting the game...\n");
                break;
            }

            // Mark the number on the Bingo card
            markNumber(bingoCard, userInput);
            printf("Marked the number: %d\n", userInput);

            // Print the updated Bingo card
            printCard(bingoCard);

            // Check for win
            if (checkWin(bingoCard)) {
                printf("BINGO! You won!\n");
                break;
            }
        }

        // Ask for replay
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
        
    } while (playAgain == 'y');

    printf("Thank you for playing!\n");
    return 0;
}

void fillCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int i, j;
    int num;

    // Initialize column limits
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            card[i][j] = 0; // Initialize card with zeros
        }
    }

    // Fill the Bingo card with random numbers
    for (i = 0; i < BINGO_SIZE; i++) {
        int colStart = i * 15 + 1; 
        int colEnd = colStart + 15; 
        int numbers[15] = {0}; 

        // Fill a column with unique values
        for (j = 0; j < 5; j++) {
            do {
                num = rand() % colEnd + colStart; 
            } while (numbers[num - colStart]);

            numbers[num - colStart] = 1; 
            card[j][i] = num; 
        }
    }
    card[2][2] = 0; // Free space
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0)
                printf(" *  "); // Free space marked
            else
                printf("%-3d ", card[i][j]);
        }
        printf("\n");
    }
}

int checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    int i;

    // Check rows
    for (i = 0; i < BINGO_SIZE; i++) {
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 &&
            card[i][3] == 0 && card[i][4] == 0) {
            return 1;
        }
    }

    // Check columns
    for (i = 0; i < BINGO_SIZE; i++) {
        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 &&
            card[3][i] == 0 && card[4][i] == 0) {
            return 1;
        }
    }

    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 &&
         card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 &&
         card[3][1] == 0 && card[4][0] == 0)) {
        return 1;
    }

    return 0; // No win
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int num) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == num) {
                card[i][j] = 0; // Mark the number as 0
                return;
            }
        }
    }
}

void drawNumber(int *drawnNumbers, int count) {
    int num;

    while (1) {
        num = rand() % MAX_NUM + 1; // Draw a random number between 1 and 75
        if (!drawnNumbers[num - 1]) {
            drawnNumbers[num - 1] = 1; // Mark as drawn
            printf("Drawn number: %d\n", num);
            break;
        }
    }
}