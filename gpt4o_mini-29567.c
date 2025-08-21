//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

// Function prototypes
void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *num);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int num);
void playBingo();

int main() {
    srand(time(NULL)); // Seed the random number generator
    playBingo();
    return 0;
}

void playBingo() {
    int card[BINGO_SIZE][BINGO_SIZE] = {0};
    bool gameWon = false;

    initializeCard(card);

    printf("Welcome to C Bingo Simulator!\n");
    printf("Your Bingo Card:\n");
    printCard(card);

    while (!gameWon) {
        int drawnNum;
        drawNumber(&drawnNum);
        printf("\nDrawn Number: %d\n", drawnNum);
        markNumber(card, drawnNum);
        printf("Updated Bingo Card:\n");
        printCard(card);
        gameWon = checkWin(card);
    }

    printf("\nBingo! You've got a winning card!\n");
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Unique number range for each column
    int ranges[BINGO_SIZE][2] = { {1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75} };
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        while (count < BINGO_SIZE) {
            int num = rand() % (ranges[i][1] - ranges[i][0] + 1) + ranges[i][0];
            bool unique = true;
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card[j][i] == num) {
                    unique = false;
                    break;
                }
            }
            if (unique) {
                card[count][i] = num;
                count++;
            }
        }
    }
    // Set the middle space to a free space for a 5x5 card
    card[2][2] = 0; // Free space
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("-----------------------------\n");
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        printf("|");
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" * |"); // Free space represented by *
            } else {
                printf("%2d |", card[i][j]);
            }
        }
        printf("\n-----------------------------\n");
    }
}

void drawNumber(int *num) {
    *num = rand() % 75 + 1; // Draw number between 1 and 75
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], int num) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == num) {
                card[i][j] = 0; // Mark the number as drawn
                printf("Number %d marked on your card.\n", num);
            }
        }
    }
}

bool checkWin(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for win
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool rowWin = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0) {
                rowWin = false;
                break;
            }
        }
        if (rowWin) return true;

        bool colWin = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[j][i] != 0) {
                colWin = false;
                break;
            }
        }
        if (colWin) return true;
    }

    // Check diagonal wins
    bool diagWin1 = true, diagWin2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) {
            diagWin1 = false;
        }
        if (card[i][BINGO_SIZE - 1 - i] != 0) {
            diagWin2 = false;
        }
    }

    return diagWin1 || diagWin2;
}