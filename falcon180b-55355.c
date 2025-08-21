//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define NUM_BINGO 25

void generateBingoCard(int card[MAX_ROWS][MAX_COLS]) {
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            card[row][col] = rand() % NUM_BINGO + 1;
        }
    }
}

void printBingoCard(int card[MAX_ROWS][MAX_COLS]) {
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            printf("%d ", card[row][col]);
        }
        printf("\n");
    }
}

void playBingo(int card[MAX_ROWS][MAX_COLS], int numbers[NUM_BINGO]) {
    int row, col, num;
    for (num = 0; num < NUM_BINGO; num++) {
        printf("Number %d: %d\n", num + 1, numbers[num]);
        for (row = 0; row < MAX_ROWS; row++) {
            for (col = 0; col < MAX_COLS; col++) {
                if (card[row][col] == numbers[num]) {
                    card[row][col] = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int card[MAX_ROWS][MAX_COLS];
    int numbers[NUM_BINGO];
    generateBingoCard(card);
    printBingoCard(card);
    for (int i = 0; i < NUM_BINGO; i++) {
        numbers[i] = rand() % NUM_BINGO + 1;
        printf("Number %d: %d\n", i + 1, numbers[i]);
    }
    playBingo(card, numbers);
    return 0;
}