//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define BINGO_NUMS 75

void clearScreen() {
    printf("\033[H\033[J");
}

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int used[75] = {0};
    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (end - start + 1) + start;
            } while (used[num - 1]);
            used[num - 1] = 1;
            card[row][col] = num;
        }
    }
    card[2][2] = 0; // Free space
}

void displayBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nB   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf("[ * ] ");
            } else {
                printf("[%2d] ", card[row][col]);
            }
        }
        printf("\n");
    }
}

bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        bool win = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }

    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        bool win = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }

    // Check diagonals
    bool win = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) {
            win = false;
            break;
        }
    }
    if (win) return true;

    win = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][BINGO_SIZE - 1 - i] != 0) {
            win = false;
            break;
        }
    }

    return win;
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int calledNumbers[BINGO_NUMS] = {0};
    int numCalls = 0;
    bool gameWon = false;

    generateBingoCard(bingoCard);
    clearScreen();
    displayBingoCard(bingoCard);

    printf("=== Bingo Game Start! ===\n");

    while (!gameWon) {
        int number;
        do {
            number = rand() % BINGO_NUMS + 1;
        } while (calledNumbers[number - 1]);

        calledNumbers[number - 1] = 1;
        numCalls++;

        printf("Number called: %d\n", number);
        markNumber(bingoCard, number);
        clearScreen();
        displayBingoCard(bingoCard);
        gameWon = checkBingo(bingoCard);

        if (numCalls % 5 == 0) {
            printf("Press Enter to continue...\n");
            getchar(); // Wait for the player to press enter
        }
    }

    printf("Bingo! You won after %d calls!\n", numCalls);
    return 0;
}