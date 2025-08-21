//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

int bingo_card[BINGO_SIZE][BINGO_SIZE];
int bingo_drawn[BINGO_NUMBERS];

int bingo_check(int x, int y) {
    int i, j;

    // Check row
    for (i = 0; i < BINGO_SIZE; i++) {
        if (bingo_card[x][i] != -1) {
            return 0;
        }
    }

    // Check column
    for (j = 0; j < BINGO_SIZE; j++) {
        if (bingo_card[j][y] != -1) {
            return 0;
        }
    }

    // Check diagonal
    if (x == y) {
        for (i = 0; i < BINGO_SIZE; i++) {
            if (bingo_card[i][i] != -1) {
                return 0;
            }
        }
    }

    // Check anti-diagonal
    if (x + y == BINGO_SIZE - 1) {
        for (i = 0; i < BINGO_SIZE; i++) {
            if (bingo_card[i][BINGO_SIZE - 1 - i] != -1) {
                return 0;
            }
        }
    }

    return 1;
}

int bingo_draw(int number) {
    int x, y;

    // Find number on card
    for (x = 0; x < BINGO_SIZE; x++) {
        for (y = 0; y < BINGO_SIZE; y++) {
            if (bingo_card[x][y] == number) {
                // Mark number as drawn
                bingo_card[x][y] = -1;

                // Check for bingo
                if (bingo_check(x, y)) {
                    return 1;
                }

                return 0;
            }
        }
    }

    return 0;
}

int bingo_generate() {
    int i, j;

    // Initialize card
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            bingo_card[i][j] = -1;
        }
    }

    // Generate numbers
    for (i = 0; i < BINGO_NUMBERS; i++) {
        bingo_drawn[i] = 0;
    }

    // Draw numbers until bingo is achieved
    while (1) {
        // Generate random number
        int number = rand() % BINGO_NUMBERS;

        // Check if number has already been drawn
        if (bingo_drawn[number] == 1) {
            continue;
        }

        // Mark number as drawn
        bingo_drawn[number] = 1;

        // Draw number on card
        if (bingo_draw(number)) {
            return number;
        }
    }
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Generate bingo card
    int winning_number = bingo_generate();

    // Print winning number
    printf("Winning number: %d\n", winning_number);

    // Print bingo card
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    return 0;
}