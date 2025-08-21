//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Fill the Bingo card with random numbers
    for (int i = 0; i < BINGO_SIZE; i++) {
        int columnStart = i * 15 + 1;
        int columnEnd = columnStart + 15;
        for (int j = 0; j < BINGO_SIZE; j++) {
            int num;
            bool unique;
            do {
                unique = true;
                num = rand() % (columnEnd - columnStart) + columnStart;
                // Check for duplicates
                for (int k = 0; k < j; k++) {
                    if (card[k][i] == num) {
                        unique = false;
                        break;
                    }
                }
            } while (!unique);
            card[j][i] = num;
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark as found
                return;
            }
        }
    }
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool rowComplete = true;
        bool colComplete = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0) rowComplete = false;
            if (card[j][i] != 0) colComplete = false;
        }
        if (rowComplete || colComplete) return true;
    }
    
    // Check diagonals
    bool diagonal1Complete = true;
    bool diagonal2Complete = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diagonal1Complete = false;
        if (card[i][BINGO_SIZE - 1 - i] != 0) diagonal2Complete = false;
    }
    
    return diagonal1Complete || diagonal2Complete;
}

int main() {
    srand(time(NULL)); // Seed random number generator
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);
    
    char action;
    int callNumber, rounds = 0;

    printf("Welcome to Bingo! Call numbers between 1 and 75. (Press 'c' to call a number or 'q' to quit)\n");

    while (true) {
        printf("Enter an action (c to call a number, q to quit): ");
        scanf(" %c", &action);

        if (action == 'c') {
            printf("Enter a number to call: ");
            scanf("%d", &callNumber);
            if (callNumber < 1 || callNumber > MAX_NUMBER) {
                printf("Invalid number! Please enter a number between 1 and 75.\n");
                continue;
            }
            markNumber(bingoCard, callNumber);
            printBingoCard(bingoCard);
            rounds++;

            if (checkBingo(bingoCard)) {
                printf("Bingo! You've won in %d rounds!\n", rounds);
                break;
            }
        } else if (action == 'q') {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else {
            printf("Invalid action! Please try again.\n");
        }
    }

    return 0;
}