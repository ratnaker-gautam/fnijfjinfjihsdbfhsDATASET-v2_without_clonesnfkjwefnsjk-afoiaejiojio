//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[BINGO_SIZE][15] = {
        {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15},  // B
        {16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30}, // I
        {31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45}, // N
        {46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60}, // G
        {61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75}  // O
    };

    for (int col = 0; col < BINGO_SIZE; col++) {
        int selected[15] = {0};
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % 15; // Random number between 0-14
            } while (selected[num] != 0);
            selected[num] = 1;
            card[row][col] = numbers[col][num];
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

bool markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Marking the number as 0
                return true;
            }
        }
    }
    return false;
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) {
            return true; // Check rows
        }
        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0) {
            return true; // Check columns
        }
    }
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) {
        return true; // Check diagonal
    }
    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0) {
        return true; // Check reverse diagonal
    }
    return false;
}

void playBingo() {
    int card[BINGO_SIZE][BINGO_SIZE];
    int numberDrawn;
    bool bingo = false;

    generateBingoCard(card);
    printBingoCard(card);

    while (!bingo) {
        printf("\nPress Enter to draw a number...\n");
        getchar();
        numberDrawn = rand() % 75 + 1; // Draw a number between 1-75
        printf("Number drawn: %d\n", numberDrawn);
        
        if (markNumber(card, numberDrawn)) {
            printf("Marked the number!\n");
        } else {
            printf("Number %d not on card.\n", numberDrawn);
        }

        printBingoCard(card);

        bingo = checkBingo(card);
        if (bingo) {
            printf("BINGO! You've won!\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    printf("Welcome to Bingo!\n");
    playBingo();
    return 0;
}