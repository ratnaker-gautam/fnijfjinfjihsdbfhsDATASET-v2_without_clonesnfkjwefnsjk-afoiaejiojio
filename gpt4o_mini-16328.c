//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75
#define NUM_CALLS 25

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int colRanges[5][2] = {{1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75}};
    for (int col = 0; col < BINGO_SIZE; col++) {
        int numbers[BINGO_SIZE];
        for (int i = 0; i < BINGO_SIZE; i++) {
            numbers[i] = colRanges[col][0] + rand() % (colRanges[col][1] - colRanges[col][0] + 1);
        }
        // Ensure no duplicates in column
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = i + 1; j < BINGO_SIZE; j++) {
                if (numbers[i] == numbers[j]) {
                    numbers[j] = colRanges[col][0] + rand() % (colRanges[col][1] - colRanges[col][0] + 1);
                }
            }
        }
        for (int row = 0; row < BINGO_SIZE; row++) {
            card[row][col] = numbers[row];
        }
    }
    card[2][2] = 0; // Free space
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("B   I   N   G   O\n");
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
    printf("\n");
}

void markCard(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark as called
            }
        }
    }
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool rowComplete = true, colComplete = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0) rowComplete = false;
            if (card[col][row] != 0) colComplete = false;
        }
        if (rowComplete || colComplete) return true;
    }
    // Check diagonals
    bool diag1Complete = true, diag2Complete = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diag1Complete = false;
        if (card[i][BINGO_SIZE - 1 - i] != 0) diag2Complete = false;
    }
    return diag1Complete || diag2Complete;
}

int main() {
    srand(time(NULL));
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    bool calledNumbers[MAX_NUM + 1] = {false}; // Track called numbers
    int calls[NUM_CALLS];

    generateBingoCard(bingoCard);
    printCard(bingoCard);

    printf("Starting Bingo Game! Drawing numbers...\n\n");

    for (int i = 0; i < NUM_CALLS; i++) {
        int randNum;
        do {
            randNum = 1 + rand() % MAX_NUM;
        } while (calledNumbers[randNum]);
        calledNumbers[randNum] = true;
        calls[i] = randNum;
        printf("Number called: %d\n", randNum);
        markCard(bingoCard, randNum);
        printCard(bingoCard);

        if (checkBingo(bingoCard)) {
            printf("Bingo! You've won!\n");
            break;
        }
        sleep(1); // Pause for effect
    }

    printf("Game Over!\n");
    return 0;
}