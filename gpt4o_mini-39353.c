//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

void initialize_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Fill the board with unique random numbers
    int used[75] = {0}; // To track used numbers
    int num, count = 0;

    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            do {
                num = rand() % 75 + 1; // Bingo numbers are 1-75
            } while (used[num - 1]); // Check if the number is already used

            used[num - 1] = 1; // Mark this number as used
            board[i][j] = num; // Assign the number to the board
            count++;
        }
    }

    board[2][2] = 0; // Free space in the center
}

void print_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == 0)
                printf(" *  ");
            else
                printf("%2d  ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool mark_number(int board[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == number) {
                board[i][j] = 0; // Mark the number
                return true;
            }
        }
    }
    return false;
}

bool check_bingo(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((board[i][0] == 0 && board[i][1] == 0 && board[i][2] == 0 && 
             board[i][3] == 0 && board[i][4] == 0) ||
            (board[0][i] == 0 && board[1][i] == 0 && board[2][i] == 0 && 
             board[3][i] == 0 && board[4][i] == 0)) {
            return true;
        }
    }

    // Check diagonals
    if ((board[0][0] == 0 && board[1][1] == 0 && 
         board[2][2] == 0 && board[3][3] == 0 && 
         board[4][4] == 0) ||
        (board[0][4] == 0 && board[1][3] == 0 && 
         board[2][2] == 0 && board[3][1] == 0 && 
         board[4][0] == 0)) {
        return true;
    }

    return false;
}

int main() {
    srand(time(0)); // Seed random number generator
    int board[BINGO_SIZE][BINGO_SIZE];
    int drawn_number;
    bool game_over = false;

    initialize_board(board);
    printf("Your Bingo Card:\n");
    print_board(board);

    while (!game_over) {
        printf("Press Enter to draw a number...");
        getchar();
        drawn_number = rand() % 75 + 1; // Random number from 1 to 75
        printf("Drawn number: %d\n", drawn_number);

        if (mark_number(board, drawn_number)) {
            printf("You got a match!\n");
            print_board(board);
        } else {
            printf("Number %d not on the board.\n", drawn_number);
        }

        if (check_bingo(board)) {
            printf("Bingo! You've won!\n");
            print_board(board);
            game_over = true;
        }
    }

    return 0;
}