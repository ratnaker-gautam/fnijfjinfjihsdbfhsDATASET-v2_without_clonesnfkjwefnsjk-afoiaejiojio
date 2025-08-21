//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5

int main() {
    srand(time(0));

    int board[NUM_ROWS][NUM_COLS];
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = rand() % 100 + 1;
        }
    }

    printf("Here is your bingo board:\n");
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    int called_numbers[100];
    for (int i = 0; i < 100; i++) {
        called_numbers[i] = rand() % 100 + 1;
    }

    printf("Here are the 100 numbers to be called:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d ", called_numbers[i]);
    }
    printf("\n");

    int player_numbers[NUM_ROWS][NUM_COLS];
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            player_numbers[i][j] = rand() % 100 + 1;
        }
    }

    int winning_numbers[NUM_ROWS][NUM_COLS];
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            winning_numbers[i][j] = rand() % 100 + 1;
        }
    }

    int winning_player = 0;
    int called_number = 0;
    int called_column = 0;
    int called_row = 0;
    int called_diagonal = 0;

    while (called_number < 100) {
        if (called_numbers[called_number] == winning_numbers[called_row][called_column]) {
            winning_player = called_row + called_column * NUM_ROWS;
            printf("Bingo!\n");
            break;
        }

        called_number++;

        if (called_number % 5 == 0) {
            called_row = (called_row + 1) % NUM_ROWS;
            called_column = (called_column + 1) % NUM_COLS;

            if (called_row == called_column) {
                called_diagonal = 1;
            } else {
                called_diagonal = 0;
            }
        } else {
            called_row = (called_row + 1) % NUM_ROWS;
            called_column = (called_column + 1) % NUM_COLS;

            if (called_row == called_column) {
                called_diagonal = 0;
            } else {
                called_diagonal = 1;
            }
        }
    }

    if (winning_player == 0) {
        printf("No one won this game.\n");
    } else {
        printf("The winner is player %d!\n", winning_player);
    }

    return 0;
}