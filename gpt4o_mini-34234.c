//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define RANDOM_NUM_LIMIT 75

void initializeBoard(int board[BINGO_SIZE][BINGO_SIZE]);
void printBoard(int board[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int board[BINGO_SIZE][BINGO_SIZE], int number);
bool checkBingo(int board[BINGO_SIZE][BINGO_SIZE]);
void generateRandomNumbers(int *arr, int size);

int main() {
    int bingoBoard[BINGO_SIZE][BINGO_SIZE];
    int drawnNumbers[RANDOM_NUM_LIMIT] = {0};
    int number;
    bool gameWon = false;

    srand(time(NULL));

    initializeBoard(bingoBoard);
    printf("Welcome to the C Bingo Simulator!\n");
    printf("Your Bingo Board is Ready:\n");
    printBoard(bingoBoard);

    while (!gameWon) {
        printf("Drawing a number ...\n");

        // Generate unique random number to pick
        generateRandomNumbers(drawnNumbers, RANDOM_NUM_LIMIT);
        number = drawnNumbers[rand() % RANDOM_NUM_LIMIT];

        printf("Drawn Number: %d\n", number);
        markNumber(bingoBoard, number);
        printBoard(bingoBoard);

        gameWon = checkBingo(bingoBoard);

        if (gameWon) {
            printf("Bingo! You won!\n");
        }
    }

    return 0;
}

void initializeBoard(int board[BINGO_SIZE][BINGO_SIZE]) {
    int num;
    bool found;

    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            found = true;
            while (found) {
                found = false;
                num = (rand() % RANDOM_NUM_LIMIT) + 1;  // Numbers from 1 to 75
                for (int k = 0; k < j; k++) {
                    if (board[i][k] == num) {
                        found = true;  // Found a duplicate
                        break;
                    }
                }
            }
            board[i][j] = num;
        }
    }
    board[BINGO_SIZE / 2][BINGO_SIZE / 2] = 0; // Free space in the center
}

void printBoard(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O \n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" *  "); // Free space marked with *
            } else {
                printf("%-3d ", board[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void markNumber(int board[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == number) {
                board[i][j] = 0; // Mark number as 0 (marked)
                printf("Number %d marked on the board.\n", number);
            }
        }
    }
}

bool checkBingo(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (board[i][0] == 0 && board[i][1] == 0 && board[i][2] == 0 && 
            board[i][3] == 0 && board[i][4] == 0) {
            return true; // Bingo in row
        }
        if (board[0][i] == 0 && board[1][i] == 0 && board[2][i] == 0 && 
            board[3][i] == 0 && board[4][i] == 0) {
            return true; // Bingo in column
        }
    }
    
    // Check diagonals
    if (board[0][0] == 0 && board[1][1] == 0 && board[2][2] == 0 && 
        board[3][3] == 0 && board[4][4] == 0) {
        return true; // Bingo in left diagonal
    }
    if (board[0][4] == 0 && board[1][3] == 0 && board[2][2] == 0 && 
        board[3][1] == 0 && board[4][0] == 0) {
        return true; // Bingo in right diagonal
    }

    return false; // No bingo found
}

void generateRandomNumbers(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = i + 1;
    }

    for (int i = 0; i < size; i++) {
        int j = rand() % size; // Pick a random index to swap
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp; // Swap the values
    }
}