//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 4
#define COLS 4

int main() {
    int board[ROWS][COLS];
    int choice;
    bool match = false;
    int tries = 0;
    int matches = 0;
    int player = 1;
    int computer = 2;

    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = -1;
        }
    }

    for (int i = 0; i < ROWS * COLS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        while (board[row][col]!= -1) {
            row = rand() % ROWS;
            col = rand() % COLS;
        }

        board[row][col] = i + 1;
    }

    while (match == false) {
        printf("Player %d's turn.\n", player);
        system("clear");

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                printf(" %d ", board[i][j]);
            }
            printf("\n");
        }

        printf("Enter your choice: ");
        scanf("%d", &choice);

        int row = choice / COLS;
        int col = choice % COLS;

        if (board[row][col] == -1) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        if (player == 1) {
            board[row][col] = 1;
        } else {
            board[row][col] = 2;
        }

        match = true;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j] == -1) {
                    match = false;
                    break;
                }
            }
            if (!match) {
                break;
            }
        }

        if (match) {
            printf("Congratulations, you win!\n");
            exit(0);
        } else {
            player =!player;
            tries++;
        }

        if (tries == 10) {
            printf("Game over. No match found.\n");
            exit(0);
        }
    }

    return 0;
}