//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUM] = {0};
    for (int j = 0; j < BINGO_SIZE; j++) {
        int columnNumbers[BINGO_SIZE];
        for (int k = 0; k < BINGO_SIZE; k++) {
            int unique_num;
            do {
                unique_num = ((j * 15) + 1) + rand() % 15;
            } while (numbers[unique_num - 1]);
            numbers[unique_num - 1] = 1;
            columnNumbers[k] = unique_num;        
        }
        for (int k = 0; k < BINGO_SIZE; k++) {
            card[k][j] = columnNumbers[k];
        }
    }
    card[2][2] = 0; // Free space
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B    I    N    G    O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ", card[i][j]);
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void markCard(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark the number by setting it to 0
            }
        }
    }
}

int checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        // Check rows
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0)
            return 1;
        // Check columns
        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)
            return 1;
    }
    // Check diagonals
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0)
        return 1;
    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)
        return 1;

    return 0; // Not a winning card
}

int main() {
    srand(time(NULL));
    int playerCard[BINGO_SIZE][BINGO_SIZE];
    initializeCard(playerCard);
    printf("Welcome to the peaceful Bingo Game!\n\n");
    printCard(playerCard);

    int drawnNumbers[MAX_NUM] = { 0 };
    int numberDrawn, rounds = 0;

    while (1) {
        printf("Press Enter to draw a number...");
        getchar(); // Wait for user input

        do {
            numberDrawn = rand() % MAX_NUM + 1;
        } while (drawnNumbers[numberDrawn - 1]);

        drawnNumbers[numberDrawn - 1] = 1; // Mark number as drawn
        printf("Drawn number: %d\n", numberDrawn);
        markCard(playerCard, numberDrawn);
        printCard(playerCard);

        if (checkWin(playerCard)) {
            printf("Congratulations! You have won Bingo!\n");
            break;
        }

        if (++rounds >= 75) {
            printf("No more numbers left to draw. The game ends.\n");
            break;
        }
    }
    return 0;
}