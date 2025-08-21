//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5

void initializeBoard(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE]);
void markNumber(int board[SIZE][SIZE], int number);
bool checkWin(int board[SIZE][SIZE]);
void generateRandomNumbers(int *numbers, int size, int range);
void playBingo();

int main() {
    srand(time(NULL)); // Seed the random number generator
    printf("Welcome to the Bingo Game!\n");
    playBingo();
    return 0;
}

void playBingo() {
    int playerBoard[SIZE][SIZE];
    int drawnNumbers[75] = {0};
    int drawnCount = 0;
    initializeBoard(playerBoard);

    // Generate and print the player's board
    printf("\nYour Bingo Board:\n");
    printBoard(playerBoard);

    while (true) {
        // Generate random drawn number from the Bingo range
        int drawnNumber = rand() % 75 + 1;

        // Ensure we don't draw duplicates
        while (drawnNumbers[drawnNumber - 1]) {
            drawnNumber = rand() % 75 + 1;
        }

        drawnNumbers[drawnNumber - 1] = 1;
        drawnCount++;

        printf("\nDrawn Number: %d\n", drawnNumber);
        markNumber(playerBoard, drawnNumber);
        printBoard(playerBoard);

        // Check for Bingo
        if (checkWin(playerBoard)) {
            printf("\nCongratulations! You have Bingo!\n");
            break;
        }

        // Small delay for the next number
        printf("Press Enter to draw the next number...");
        while (getchar() != '\n');
    }
}

void initializeBoard(int board[SIZE][SIZE]) {
    int numbers[75];
    generateRandomNumbers(numbers, 75, 75);

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = numbers[i * SIZE + j];
        }
    }

    // Free the center space
    board[SIZE / 2][SIZE / 2] = 0; // Free/Marked space
}

void printBoard(int board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%-3d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

void markNumber(int board[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == number) {
                board[i][j] = 0; // Mark as bingo (or free space)
            }
        }
    }
}

bool checkWin(int board[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        bool rowWin = true;
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] != 0) {
                rowWin = false;
                break;
            }
        }
        if (rowWin) return true;
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        bool colWin = true;
        for (int i = 0; i < SIZE; i++) {
            if (board[i][j] != 0) {
                colWin = false;
                break;
            }
        }
        if (colWin) return true;
    }

    // Check diagonals
    bool diagWin1 = true, diagWin2 = true;
    for (int i = 0; i < SIZE; i++) {
        if (board[i][i] != 0) {
            diagWin1 = false;
        }
        if (board[i][SIZE - i - 1] != 0) {
            diagWin2 = false;
        }
    }
    return diagWin1 || diagWin2;
}

void generateRandomNumbers(int *numbers, int size, int range) {
    for (int i = 0; i < size; i++) {
        numbers[i] = i + 1;
    }
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
}