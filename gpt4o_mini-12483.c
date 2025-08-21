//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define NUMBERS_COPIED 75

// Function prototypes
void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
bool markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]);
void clearScreen();
void initializeNumbers(int arr[NUMBERS_COPIED]);
int drawNumber(int arr[NUMBERS_COPIED]);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    int numbers[NUMBERS_COPIED];
    int drawnNumber;
    char playAgain;
    
    // Seed the random number generator
    srand(time(NULL));

    // Initialize bingo numbers
    initializeNumbers(numbers);
    
    // Generate a Bingo card
    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);

    do {
        drawnNumber = drawNumber(numbers);
        if (drawnNumber == -1) {
            printf("All numbers have been drawn.\n");
            break;
        }

        printf("Drawn number: %d\n", drawnNumber);

        if (markNumber(bingoCard, drawnNumber)) {
            printf("Marked on card. Here's your updated card:\n");
            printBingoCard(bingoCard);

            if (checkWin(bingoCard)) {
                printf("Bingo! You've won!\n");
                break;
            }
        } else {
            printf("Number not on card.\n");
        }

        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &playAgain);
        clearScreen();
        if (playAgain != 'y' && playAgain != 'Y') {
            break;
        }

    } while (true);

    printf("Game Over!\n");
    return 0;
}

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[NUMBERS_COPIED] = {0};
    initializeNumbers(numbers);
    
    for (int col = 0; col < BINGO_SIZE; col++) {
        int count = 0;
        int columnNumbers[15];  // Each column will have specific number range
        for (int i = 0; i < 15; i++) {
            columnNumbers[i] = (col * 15) + i + 1; // Fill column with numbers in range
        }

        // Shuffle and pick 5 unique numbers for the column
        for (int row = 0; row < BINGO_SIZE; row++) {
            card[row][col] = columnNumbers[rand() % 15];
        }
    }
    
    card[2][2] = 0; // Set the center space to free
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

bool markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number
                return true;
            }
        }
    }
    return false;
}

bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        if (card[row][0] == 0 && card[row][1] == 0 && card[row][2] == 0 &&
            card[row][3] == 0 && card[row][4] == 0) {
            return true;
        }
    }

    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        if (card[0][col] == 0 && card[1][col] == 0 && card[2][col] == 0 &&
            card[3][col] == 0 && card[4][col] == 0) {
            return true;
        }
    }

    // Check diagonals
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 &&
        card[3][3] == 0 && card[4][4] == 0) {
        return true;
    }

    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 &&
        card[3][1] == 0 && card[4][0] == 0) {
        return true;
    }

    return false;
}

void clearScreen() {
    printf("\033[H\033[J");
}

void initializeNumbers(int arr[NUMBERS_COPIED]) {
    for (int i = 0; i < NUMBERS_COPIED; i++) {
        arr[i] = i + 1; // Fill the array with numbers 1 to 75
    }
}

int drawNumber(int arr[NUMBERS_COPIED]) {
    int index = rand() % NUMBERS_COPIED;
    if (arr[index] == 0) {
        return drawNumber(arr); // Find a number that hasn't been drawn
    } else {
        int number = arr[index];
        arr[index] = 0; // Mark this number as drawn
        return number;
    }
}