//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void initializeBoard(int board[BINGO_SIZE][BINGO_SIZE]);
void printBoard(int board[BINGO_SIZE][BINGO_SIZE]);
void markBoard(int board[BINGO_SIZE][BINGO_SIZE], int number);
int checkWin(int board[BINGO_SIZE][BINGO_SIZE]);
void generateNumbers(int numbers[MAX_NUM]);
void drawNumbers(int numbers[MAX_NUM], int drawn[MAX_NUM], int *drawCount);
void playGame();

int main() {
    playGame();
    return 0;
}

void playGame() {
    int board[BINGO_SIZE][BINGO_SIZE];
    int numbers[MAX_NUM];
    int drawn[MAX_NUM] = {0};
    int drawCount = 0;

    initializeBoard(board);
    generateNumbers(numbers);
    
    printf("Welcome to Bingo!\n");
    printBoard(board);
    
    while (1) {
        drawNumbers(numbers, drawn, &drawCount);
        printf("\nNumbers drawn: ");
        for (int i = 0; i < drawCount; i++) {
            printf("%d ", drawn[i]);
        }
        printf("\n");

        for (int i = 0; i < drawCount; i++) {
            markBoard(board, drawn[i]);
        }

        printBoard(board);
        
        if (checkWin(board)) {
            printf("Congratulations! You've won the Bingo!\n");
            break;
        }

        char choice;
        printf("Do you want to continue drawing numbers? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y' && choice != 'Y') {
            printf("Thank you for playing!\n");
            break;
        }
    }
}

void initializeBoard(int board[BINGO_SIZE][BINGO_SIZE]) {
    srand(time(NULL));
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            board[i][j] = 0;  // Initialize to 0
        }
    }

    board[2][2] = -1; // Free space in the center
}

void printBoard(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nBingo Board:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == -1) {
                printf(" X "); // Mark free space
            } else {
                printf("%2d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

void markBoard(int board[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == number) {
                board[i][j] = -1; // Mark the number as drawn
            }
        }
    }
}

int checkWin(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check Rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int win = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] != -1) {
                win = 0;
                break;
            }
        }
        if (win) return 1;
    }

    // Check Columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int win = 1;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (board[i][j] != -1) {
                win = 0;
                break;
            }
        }
        if (win) return 1;
    }

    // Check Diagonals
    int win1 = 1, win2 = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (board[i][i] != -1) win1 = 0;
        if (board[i][BINGO_SIZE - i - 1] != -1) win2 = 0;
    }
    if (win1 || win2) return 1;

    return 0;
}

void generateNumbers(int numbers[MAX_NUM]) {
    for (int i = 0; i < MAX_NUM; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers
    for (int i = 0; i < MAX_NUM; i++) {
        int randomIndex = rand() % MAX_NUM;
        int temp = numbers[i];
        numbers[i] = numbers[randomIndex];
        numbers[randomIndex] = temp;
    }
}

void drawNumbers(int numbers[MAX_NUM], int drawn[MAX_NUM], int *drawCount) {
    if (*drawCount >= MAX_NUM) {
        printf("All numbers have been drawn!\n");
        return;
    }

    drawn[*drawCount] = numbers[*drawCount];
    (*drawCount)++;
}