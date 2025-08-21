//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4
#define MAX_NUM 9

void initializeGameBoard(int board[SIZE][SIZE]);
void displayBoard(int board[SIZE][SIZE], bool revealed[SIZE][SIZE]);
bool checkMatch(int firstRow, int firstCol, int secondRow, int secondCol, int board[SIZE][SIZE]);
bool checkWin(bool revealed[SIZE][SIZE]);
void playGame(int board[SIZE][SIZE]);

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    initializeGameBoard(board);
    
    printf("Welcome to the Memory Game!\n");
    playGame(board);
    
    return 0;
}

void initializeGameBoard(int board[SIZE][SIZE]) {
    int numPairs = (SIZE * SIZE) / 2;
    int numbers[SIZE * SIZE];
    
    // Create pairs of numbers
    for (int i = 0; i < numPairs; i++) {
        numbers[i * 2] = i + 1;
        numbers[i * 2 + 1] = i + 1;
    }

    // Shuffle numbers array
    for (int i = 0; i < SIZE * SIZE; i++) {
        int randomIndex = rand() % (SIZE * SIZE);
        int temp = numbers[i];
        numbers[i] = numbers[randomIndex];
        numbers[randomIndex] = temp;
    }

    // Fill board with shuffled numbers
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = numbers[i * SIZE + j];
        }
    }
}

void displayBoard(int board[SIZE][SIZE], bool revealed[SIZE][SIZE]) {
    printf("\nCurrent Game Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf(" %d ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

bool checkMatch(int firstRow, int firstCol, int secondRow, int secondCol, int board[SIZE][SIZE]) {
    return board[firstRow][firstCol] == board[secondRow][secondCol];
}

bool checkWin(bool revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (!revealed[i][j]) {
                return false;
            }
        }
    }
    return true;
}

void playGame(int board[SIZE][SIZE]) {
    bool revealed[SIZE][SIZE] = {{false}};
    int firstRow, firstCol, secondRow, secondCol;
    int turns = 0;

    while (!checkWin(revealed)) {
        displayBoard(board, revealed);
        printf("Select the first card (row column): ");
        scanf("%d %d", &firstRow, &firstCol);
        revealed[firstRow][firstCol] = true;
        displayBoard(board, revealed);

        printf("Select the second card (row column): ");
        scanf("%d %d", &secondRow, &secondCol);
        revealed[secondRow][secondCol] = true;
        displayBoard(board, revealed);

        if (checkMatch(firstRow, firstCol, secondRow, secondCol, board)) {
            printf("It's a match!\n");
        } else {
            printf("No match, try again!\n");
            revealed[firstRow][firstCol] = false;
            revealed[secondRow][secondCol] = false;
            turns++;
        }

        if (checkWin(revealed)) {
            printf("Congratulations! You completed the game in %d turns.\n", turns);
        }
    }
}