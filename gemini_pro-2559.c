//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void print_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_bingo(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == -1) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (board[i][j] == -1) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (board[i][i] == -1) {
            count1++;
        }
        if (board[i][BINGO_SIZE - i - 1] == -1) {
            count2++;
        }
    }
    if (count1 == BINGO_SIZE || count2 == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the bingo board
    int board[BINGO_SIZE][BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Generate random numbers for the board
    for (int i = 0; i < BINGO_SIZE * BINGO_SIZE; i++) {
        int number = rand() % MAX_NUMBER + 1;
        int found = 0;
        while (!found) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                for (int k = 0; k < BINGO_SIZE; k++) {
                    if (board[j][k] == number) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found) {
                board[i / BINGO_SIZE][i % BINGO_SIZE] = number;
            }
        }
    }

    // Print the board
    printf("Bingo Board:\n");
    print_board(board);

    // Play the game
    int number;
    while (!check_bingo(board)) {
        // Get a random number
        number = rand() % MAX_NUMBER + 1;

        // Mark the number on the board
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (board[i][j] == number) {
                    board[i][j] = -1;
                }
            }
        }

        // Print the board
        printf("Number: %d\n", number);
        print_board(board);
    }

    // Print the winning message
    printf("Bingo!\n");

    return 0;
}