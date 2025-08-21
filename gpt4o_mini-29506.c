//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define BOARD_SIZE 4
#define MAX_PAIRS (BOARD_SIZE * BOARD_SIZE) / 2
#define MAX_TRIES 10

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE], char symbols[MAX_PAIRS]) {
    int count = 0;
    int pairs = 0;
    while (pairs < MAX_PAIRS) {
        int pos = rand() % (BOARD_SIZE * BOARD_SIZE);
        int rows = pos / BOARD_SIZE;
        int cols = pos % BOARD_SIZE;

        if (board[rows][cols] == '*') {
            board[rows][cols] = symbols[pairs];
            pairs++;
            // Place the same symbol again in a random position
            while (1) {
                pos = rand() % (BOARD_SIZE * BOARD_SIZE);
                rows = pos / BOARD_SIZE;
                cols = pos % BOARD_SIZE;

                if (board[rows][cols] == '*') {
                    board[rows][cols] = symbols[pairs - 1];
                    break;
                }
            }
        }
    }
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE], int reveal[BOARD_SIZE][BOARD_SIZE]) {
    printf("\nMemory Game Board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (reveal[i][j]) {
                printf(" %c ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

int checkGuess(char board[BOARD_SIZE][BOARD_SIZE], int firstRow, int firstCol, int secondRow, int secondCol) {
    if (board[firstRow][firstCol] == board[secondRow][secondCol]) {
        return 1; // Correct match
    }
    return 0; // Incorrect match
}

void playGame() {
    char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P'};
    char board[BOARD_SIZE][BOARD_SIZE];
    int reveal[BOARD_SIZE][BOARD_SIZE] = {0};
    int tries = 0;
    int matches = 0;

    memset(board, '*', sizeof(board));
    srand(time(NULL));
    initializeBoard(board, symbols);

    while (matches < MAX_PAIRS && tries < MAX_TRIES) {
        printBoard(board, reveal);

        int firstRow, firstCol, secondRow, secondCol;
        printf("Enter the coordinates of the first card (row and column): ");
        scanf("%d %d", &firstRow, &firstCol);
        printf("Enter the coordinates of the second card (row and column): ");
        scanf("%d %d", &secondRow, &secondCol);

        if (firstRow != secondRow || firstCol != secondCol) {
            reveal[firstRow][firstCol] = 1;
            reveal[secondRow][secondCol] = 1;
            printBoard(board, reveal);

            if (checkGuess(board, firstRow, firstCol, secondRow, secondCol)) {
                printf("Match found!\n");
                matches++;
            } else {
                printf("No match. Try again.\n");
                sleep(2);
                reveal[firstRow][firstCol] = 0;
                reveal[secondRow][secondCol] = 0;
            }
            tries++;
        } else {
            printf("You cannot select the same card twice. Try again.\n");
        }
    }

    if (matches == MAX_PAIRS) {
        printBoard(board, reveal);
        printf("Congratulations! You've matched all pairs!\n");
    } else {
        printf("Game over! You've used all your tries.\n");
    }
}

int main() {
    printf("Welcome to the Memory Game!\n");
    playGame();
    return 0;
}