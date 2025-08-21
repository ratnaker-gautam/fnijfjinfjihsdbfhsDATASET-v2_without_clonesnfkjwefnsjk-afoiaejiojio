//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *drawnNumbers, int size, int *count);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    int drawnNumbers[MAX_NUM + 1] = {0};
    int drawnCount = 0;
    char choice;

    srand(time(0)); // Seed random number generator

    generateBingoCard(bingoCard);
    
    printf("Welcome to the Bingo Simulator!\n");
    
    while (1) {
        printBingoCard(bingoCard);
        printf("Press 'd' to draw a number, 'q' to quit: ");
        scanf(" %c", &choice);

        if (choice == 'd') {
            drawNumber(drawnNumbers, MAX_NUM, &drawnCount);
            int numberToDraw = rand() % MAX_NUM + 1;
            printf("Number drawn: %d\n", numberToDraw);
            markNumber(bingoCard, numberToDraw);

            if (checkWin(bingoCard)) {
                printf("Bingo! You've won!\n");
                break;
            }
        } else if (choice == 'q') {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int colRanges[5][2] = {
        {1, 15},   // B
        {16, 30},  // I
        {31, 45},  // N
        {46, 60},  // G
        {61, 75}   // O
    };

    for (int col = 0; col < BINGO_SIZE; col++) {
        int numbersInColumn[BINGO_SIZE] = {0};
        for (int i = 0; i < BINGO_SIZE; i++) {
            int number;
            bool unique;
            do {
                unique = true;
                number = rand() % (colRanges[col][1] - colRanges[col][0] + 1) + colRanges[col][0];
                for (int j = 0; j < i; j++) {
                    if (numbersInColumn[j] == number) {
                        unique = false;
                        break;
                    }
                }
            } while (!unique);
            numbersInColumn[i] = number;
            card[i][col] = number;
        }
    }

    // Set the center space to 0 as a free space
    card[2][2] = 0;
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\n---------------------\n");
    printf("|  B |  I |  N |  G |  O |\n");
    printf("---------------------\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            printf("| %2d ", card[row][col]);
        }
        printf("|\n---------------------\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = -1; // Mark as called number
            }
        }
    }
}

bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool winRow = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != -1) {
                winRow = false;
                break;
            }
        }
        if (winRow) return true;
    }

    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool winCol = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != -1) {
                winCol = false;
                break;
            }
        }
        if (winCol) return true;
    }

    // Check diagonals
    bool winDiagonal1 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != -1) {
            winDiagonal1 = false;
            break;
        }
    }
    if (winDiagonal1) return true;

    bool winDiagonal2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][BINGO_SIZE - 1 - i] != -1) {
            winDiagonal2 = false;
            break;
        }
    }
    return winDiagonal2;
}

void drawNumber(int *drawnNumbers, int size, int *count) {
    // Drawing logic here can be elaborate if needed
    // This function currently has no operation
    // Left for you to implement if needed
}