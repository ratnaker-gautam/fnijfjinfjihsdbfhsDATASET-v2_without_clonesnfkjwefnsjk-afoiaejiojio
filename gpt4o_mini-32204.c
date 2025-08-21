//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 5
#define BOARD_SIZE 5
#define MAX_NUMBER 75

void generateBingoCard(int card[BOARD_SIZE][BOARD_SIZE]) {
    int num, i, j;
    int col_start[BOARD_SIZE] = {1, 16, 31, 46, 61};
    int col_end[BOARD_SIZE] = {15, 30, 45, 60, 75};

    for (j = 0; j < BOARD_SIZE; j++) {
        for (i = 0; i < BOARD_SIZE; i++) {
            if (j == 2 && i == 2) {
                card[i][j] = 0; // Free space in the center
            } else {
                do {
                    num = rand() % (col_end[j] - col_start[j] + 1) + col_start[j];
                } while (numAlreadyOnCard(card, num));
                card[i][j] = num;
            }
        }
    }
}

int numAlreadyOnCard(int card[BOARD_SIZE][BOARD_SIZE], int num) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (card[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

void printBingoCard(int card[BOARD_SIZE][BOARD_SIZE]) {
    printf("   B   I   N   G   O\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void callNumbers(int *numbersCalled, int *numCalledCount) {
    for (int i = 1; i <= MAX_NUMBER; i++) {
        numbersCalled[i] = 0; // Marking the number as not called
    }
    srand(time(NULL)); // Seed random number generator

    while (*numCalledCount < MAX_NUMBER) {
        int num = rand() % MAX_NUMBER + 1;

        if (numbersCalled[num] == 0) {
            numbersCalled[num] = 1; // Mark the number as called
            (*numCalledCount)++;
            printf("The Royal Herald announces: %d\n", num);
            // Delay for realism in calling
            for (volatile int wait = 0; wait < 100000000; wait++);
        }
    }
}

int checkWin(int card[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;

    // Check rows and columns
    for (row = 0; row < BOARD_SIZE; row++) {
        int winRow = 1;
        int winCol = 1;
        for (col = 0; col < BOARD_SIZE; col++) {
            if (card[row][col] != 0) winRow = 0;
            if (card[col][row] != 0) winCol = 0;
        }
        if (winRow || winCol) return 1; // Win found
    }

    // Check diagonals
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && 
        card[3][3] == 0 && card[4][4] == 0) return 1;
    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && 
        card[3][1] == 0 && card[4][0] == 0) return 1;

    return 0; // No win found
}

int main() {
    int players[MAX_PLAYERS][BOARD_SIZE][BOARD_SIZE];
    int numbersCalled[MAX_NUMBER + 1];
    int numCalledCount = 0;
    int winner = -1;

    printf("Welcome to the Grand Medieval Bingo!\n");

    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d, your Bingo card:\n", i + 1);
        generateBingoCard(players[i]);
        printBingoCard(players[i]);
        printf("\n");
    }

    callNumbers(numbersCalled, &numCalledCount);

    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (checkWin(players[i])) {
            winner = i + 1;
            break;
        }
    }

    if (winner != -1) {
        printf("Player %d has achieved Bingo! Huzzah!\n", winner);
    } else {
        printf("Alas, no winners this time. The quest continues!\n");
    }

    return 0;
}