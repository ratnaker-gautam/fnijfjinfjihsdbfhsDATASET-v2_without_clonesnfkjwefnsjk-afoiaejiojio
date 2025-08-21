//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 24

// Function to generate a random number between 1 and 75
int generateRandomNumber() {
    return rand() % 75 + 1;
}

// Function to print a bingo card
void printBingoCard(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a bingo card is a winner
int checkWinner(int card[MAX_ROWS][MAX_COLS]) {
    int i, j, count = 0;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (card[i][j] == 0) {
                count++;
            }
        }
    }
    return count == 0;
}

// Function to mark a number on a bingo card
void markNumber(int card[MAX_ROWS][MAX_COLS], int number) {
    int row, col;
    srand(time(NULL));
    row = rand() % MAX_ROWS;
    col = rand() % MAX_COLS;
    while (card[row][col]!= 0) {
        row = rand() % MAX_ROWS;
        col = rand() % MAX_COLS;
    }
    card[row][col] = number;
}

// Function to generate a random bingo card
void generateBingoCard(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            card[i][j] = generateRandomNumber();
        }
    }
}

// Function to play a game of bingo
void playBingo() {
    int card[MAX_ROWS][MAX_COLS];
    generateBingoCard(card);
    printf("Your bingo card:\n");
    printBingoCard(card);

    int numbers[MAX_NUMBERS];
    int i, j;
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = generateRandomNumber();
    }

    for (i = 0; i < MAX_NUMBERS; i++) {
        markNumber(card, numbers[i]);
        printf("Marked %d\n", numbers[i]);
        printBingoCard(card);
        if (checkWinner(card)) {
            printf("Congratulations! You won!\n");
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    playBingo();
    return 0;
}