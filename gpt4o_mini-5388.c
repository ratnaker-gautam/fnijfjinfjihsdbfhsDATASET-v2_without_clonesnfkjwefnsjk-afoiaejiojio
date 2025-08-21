//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]);
bool isNumberCalled(int calledNumbers[], int number, int count);
void callNumber(int calledNumbers[], int *count);
void clearScreen();

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    int calledNumbers[MAX_NUM] = {0};
    int calledCount = 0;
    char response;

    srand(time(NULL)); // Seed for random number generation
    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);

    printf("Welcome to Bingo! Press 'c' to call a number, 'q' to quit.\n");

    while (1) {
        response = getchar();

        if (response == 'c') {
            callNumber(calledNumbers, &calledCount);
            int number = calledNumbers[calledCount - 1];
            markNumber(bingoCard, number);
            printf("Called number: %d\n", number);
            printBingoCard(bingoCard);

            if (checkWin(bingoCard)) {
                printf("Bingo! You've won!\n");
                break;
            }
        } else if (response == 'q') {
            printf("Thank you for playing! Good bye!\n");
            break;
        }

        // Clear input buffer
        while ((response = getchar()) != '\n' && response != EOF);
    }

    return 0;
}

void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int col_start[] = {1, 16, 31, 46, 61}; // Start of each B-I-N-G-O column
    int col_end[] = {15, 30, 45, 60, 75};  // End of each B-I-N-G-O column
    bool used[MAX_NUM + 1] = {false};

    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                num = rand() % (col_end[col] - col_start[col] + 1) + col_start[col];
            } while (used[num]);
            used[num] = true;
            card[row][col] = num;
        }
    }
    card[2][2] = 0; // Free space in the center
}

void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\n B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0)
                printf(" *  ");
            else
                printf("%-3d ", card[row][col]);
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark number as called
            }
        }
    }
}

bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }

    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) || 
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }

    return false;
}

void callNumber(int calledNumbers[], int *count) {
    int number;
    do {
        number = rand() % MAX_NUM + 1;
    } while (isNumberCalled(calledNumbers, number, *count));
    calledNumbers[*count] = number;
    (*count)++;
}

bool isNumberCalled(int calledNumbers[], int number, int count) {
    for (int i = 0; i < count; i++) {
        if (calledNumbers[i] == number) {
            return true;
        }
    }
    return false;
}