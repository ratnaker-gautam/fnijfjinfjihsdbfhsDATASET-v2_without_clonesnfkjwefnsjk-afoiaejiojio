//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define MAX_NUM 75

void initializeBoard(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE]);
void markNumber(int board[SIZE][SIZE], int num);
bool checkWin(int board[SIZE][SIZE]);
void callNumbers(int *calledNumbers, int *count);
void playBingo();

int main() {
    srand(time(NULL)); // Seed for randomness
    playBingo();
    return 0;
}

void playBingo() {
    int board[SIZE][SIZE];
    int calledNumbers[MAX_NUM] = {0}; // To keep track of called numbers
    int count = 0;
    bool isWinner = false;

    // Initialize and print bingo board
    initializeBoard(board);
    printf("Welcome to Bingo!\n");
    printf("Your Bingo board:\n");
    printBoard(board);

    // Calling numbers until we encounter a winner
    while (!isWinner && count < MAX_NUM) {
        callNumbers(calledNumbers, &count);
        int currentNumber = calledNumbers[count - 1];
        printf("Number called: %d\n", currentNumber);
        markNumber(board, currentNumber);
        printf("Current Board:\n");
        printBoard(board);
        isWinner = checkWin(board);

        if (isWinner) {
            printf("Bingo! You've won!\n");
            break;
        }
    }
    
    if (!isWinner) {
        printf("No Bingo this time, better luck next time!\n");
    }
}

void initializeBoard(int board[SIZE][SIZE]) {
    int numbers[MAX_NUM] = {0}; // Array to contain all possible bingo numbers
    int count = 0;

    // Fill board with unique random numbers
    while (count < SIZE * SIZE) {
        int num = rand() % MAX_NUM + 1;
        if (!numbers[num - 1]) { // Check if number is already used
            numbers[num - 1] = 1;
            board[count / SIZE][count % SIZE] = num;
            count++;
        }
    }
    // Set the "free space" in the center of the board
    board[SIZE / 2][SIZE / 2] = 0; 
}

void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) // Free space
                printf(" *  ");
            else
                printf("%-3d ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void markNumber(int board[SIZE][SIZE], int num) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == num) {
                board[i][j] = -1; // Mark it with -1
            }
        }
    }
}

bool checkWin(int board[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        bool rowWin = true;
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] != -1) {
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
            if (board[i][j] != -1) {
                colWin = false;
                break;
            }
        }
        if (colWin) return true;
    }

    // Check diagonals
    bool diagWin1 = true, diagWin2 = true;
    for (int i = 0; i < SIZE; i++) {
        if (board[i][i] != -1) {
            diagWin1 = false;
        }
        if (board[i][SIZE - 1 - i] != -1) {
            diagWin2 = false;
        }
    }
    return diagWin1 || diagWin2;
}

void callNumbers(int *calledNumbers, int *count) {
    int num;
    bool unique;
    do {
        unique = true;
        num = rand() % MAX_NUM + 1;
        
        // Check if the number has already been called
        for (int i = 0; i < *count; i++) {
            if (calledNumbers[i] == num) {
                unique = false;
                break;
            }
        }
    } while (!unique);

    calledNumbers[*count] = num;
    (*count)++;
}