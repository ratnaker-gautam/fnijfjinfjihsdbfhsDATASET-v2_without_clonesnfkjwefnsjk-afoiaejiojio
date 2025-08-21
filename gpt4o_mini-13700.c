//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_ROWS 5
#define BINGO_COLS 5
#define MAX_NUMBER 75
#define CALLS_LIMIT 100

void initializeCard(int card[BINGO_ROWS][BINGO_COLS]) {
    for (int col = 0; col < BINGO_COLS; col++) {
        int numbers[15] = {0};
        int num_count = 0;

        for (int number = col * 15 + 1; number <= col * 15 + 15; number++) {
            numbers[num_count++] = number;
        }

        for (int row = 0; row < BINGO_ROWS; row++) {
            int rand_index = rand() % num_count;
            card[row][col] = numbers[rand_index];
            numbers[rand_index] = numbers[--num_count];
        }
    }
    card[2][2] = 0; // Free space
}

void printCard(int card[BINGO_ROWS][BINGO_COLS]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_ROWS; row++) {
        for (int col = 0; col < BINGO_COLS; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

int checkBingo(int card[BINGO_ROWS][BINGO_COLS]) {
    // Check rows
    for (int row = 0; row < BINGO_ROWS; row++) {
        int bingos = 0;
        for (int col = 0; col < BINGO_COLS; col++) {
            if (card[row][col] == -1) { // Marked number
                bingos++;
            }
        }
        if (bingos == BINGO_COLS) {
            return 1; // Bingo!
        }
    }

    // Check columns
    for (int col = 0; col < BINGO_COLS; col++) {
        int bingos = 0;
        for (int row = 0; row < BINGO_ROWS; row++) {
            if (card[row][col] == -1) {
                bingos++;
            }
        }
        if (bingos == BINGO_ROWS) {
            return 1; // Bingo!
        }
    }

    // Check diagonals
    int bingos = 0;
    for (int i = 0; i < BINGO_ROWS; i++) {
        if (card[i][i] == -1) {
            bingos++;
        }
    }
    if (bingos == BINGO_ROWS) {
        return 1; // Bingo!
    }

    bingos = 0;
    for (int i = 0; i < BINGO_ROWS; i++) {
        if (card[i][BINGO_ROWS - 1 - i] == -1) {
            bingos++;
        }
    }
    if (bingos == BINGO_ROWS) {
        return 1; // Bingo!
    }

    return 0; // No Bingo
}

void markNumber(int card[BINGO_ROWS][BINGO_COLS], int number) {
    for (int row = 0; row < BINGO_ROWS; row++) {
        for (int col = 0; col < BINGO_COLS; col++) {
            if (card[row][col] == number) {
                card[row][col] = -1;
                return;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int card[BINGO_ROWS][BINGO_COLS];
    int calledNumbers[MAX_NUMBER] = {0};
    int calls = 0;

    initializeCard(card);
    printf("Your Bingo Card:\n");
    printCard(card);

    while (calls < CALLS_LIMIT) {
        int number = rand() % MAX_NUMBER + 1;
        
        while (calledNumbers[number - 1]) {
            number = rand() % MAX_NUMBER + 1; // Avoid duplicates
        }
        calledNumbers[number - 1] = 1;
        calls++;
        
        printf("Number Called: %d\n", number);
        markNumber(card, number);

        printCard(card);

        if (checkBingo(card)) {
            printf("BINGO! You've won in %d calls!\n", calls);
            break;
        }
    }

    if (calls == CALLS_LIMIT) {
        printf("No Bingo after %d calls. Better luck next time!\n", calls);
    }

    return 0;
}