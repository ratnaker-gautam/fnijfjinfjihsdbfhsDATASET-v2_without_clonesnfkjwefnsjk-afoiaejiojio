//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUM + 1] = {0};  // To track used numbers
    int colStart[] = {1, 16, 31, 46, 61}; // The ranges for B, I, N, G, O

    for (int col = 0; col < BINGO_SIZE; col++) {
        int colEnd = colStart[col] + 14;  // Set the max for each column
        for (int row = 0; row < BINGO_SIZE; row++) {
            int number;
            do {
                number = rand() % (colEnd - colStart[col] + 1) + colStart[col];
            } while (numbers[number] == 1);  // Ensure unique numbers
            numbers[number] = 1;
            card[row][col] = number;
        }
    }
    card[2][2] = 0;  // Free space in the middle
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    printf("---------------------\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *   ");  // Free space
            } else {
                printf("%2d   ", card[row][col]);
            }
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0;  // Mark the number with 0
                return;
            }
        }
    }
}

bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 &&
             card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 &&
             card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }
    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 &&
         card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 &&
         card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }
    return false;
}

int main() {
    srand(time(0));  // Seed for random number generation

    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    generateBingoCard(bingoCard);
    
    printBingoCard(bingoCard);
    
    int calledNumbers[MAX_NUM + 1] = {0}; // Track called numbers
    int number;

    printf("Start calling numbers (Enter 1-75, 0 to stop calling):\n");
    
    while (1) {
        printf("Enter number: ");
        scanf("%d", &number);
        if (number == 0) {
            printf("Stopping the game.\n");
            break;
        }
        if (number < 1 || number > 75 || calledNumbers[number] == 1) {
            printf("Invalid or already called number. Try again.\n");
            continue;
        }

        calledNumbers[number] = 1;
        markNumber(bingoCard, number);
        printBingoCard(bingoCard);
        
        if (checkWin(bingoCard)) {
            printf("Bingo! You've won!\n");
            break;
        }
    }
    return 0;
}