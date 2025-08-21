//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 5
#define MAX_NUM 75

void initializeBoard(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE]);
void markNumber(int board[SIZE][SIZE], int number);
int checkWin(int board[SIZE][SIZE]);
int generateRandomNumber();
void shuffleNumbers(int *numbers, int size);

int main() {
    int board[SIZE][SIZE];
    int calledNumbers[MAX_NUM] = {0};
    int count = 0;
    int number, playAgain;
    
    srand(time(NULL));

    printf("Welcome to the C Bingo Simulator!\n");

    do {
        memset(board, 0, sizeof(board)); // Reset board
        initializeBoard(board);
        printf("\nYour Bingo Board:\n");
        printBoard(board);

        printf("\nStarting the game...\n");
        
        while(count < MAX_NUM) {
            number = generateRandomNumber();
            while(calledNumbers[number - 1]) { // Check if number was already called
                number = generateRandomNumber();
            }
            calledNumbers[number - 1] = 1; // Mark called number
            count++;

            printf("\nNumber called: %d\n", number);
            markNumber(board, number);
            printBoard(board);
            
            if(checkWin(board)) {
                printf("Bingo! You've won!\n");
                break;
            }

            // Simulating a short delay for better experience
            for (int i = 0; i < 200000000; i++) {}
        }

        if (!checkWin(board)) {
            printf("No Bingo this time. Better luck next time!\n");
        }

        printf("Do you want to play again? (1: Yes, 0: No): ");
        scanf("%d", &playAgain);

    } while(playAgain == 1);

    printf("Thanks for playing! Goodbye!\n");
    return 0;
}

void initializeBoard(int board[SIZE][SIZE]) {
    int numbers[SIZE * SIZE];
    for (int i = 0; i < SIZE * SIZE; i++) {
        numbers[i] = i + 1; // Numbers 1 to 25
    }
    shuffleNumbers(numbers, SIZE * SIZE);
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = numbers[i * SIZE + j];
        }
    }
    board[SIZE / 2][SIZE / 2] = 0; // Free space in the center
}

void printBoard(int board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0)
                printf(" X  "); // Marked number
            else
                printf("%2d  ", board[i][j]);
        }
        printf("\n");
    }
}

void markNumber(int board[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == number) {
                board[i][j] = 0; // Mark the number
            }
        }
    }
}

int checkWin(int board[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == 0 && board[i][1] == 0 && board[i][2] == 0 && 
            board[i][3] == 0 && board[i][4] == 0) {
            return 1; // Row win
        }
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] == 0 && board[1][j] == 0 && board[2][j] == 0 && 
            board[3][j] == 0 && board[4][j] == 0) {
            return 1; // Column win
        }
    }

    // Check diagonals
    if ((board[0][0] == 0 && board[1][1] == 0 && board[2][2] == 0 && 
         board[3][3] == 0 && board[4][4] == 0) || 
        (board[0][4] == 0 && board[1][3] == 0 && board[2][2] == 0 && 
         board[3][1] == 0 && board[4][0] == 0)) {
        return 1; // Diagonal win
    }

    return 0; // No win
}

int generateRandomNumber() {
    return rand() % MAX_NUM + 1; // Generate random number from 1 to 75
}

void shuffleNumbers(int *numbers, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
}