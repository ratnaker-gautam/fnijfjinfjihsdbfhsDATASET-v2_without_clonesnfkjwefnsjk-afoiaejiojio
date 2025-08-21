//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_CARDS 25

// Function to initialize the bingo card with random numbers
void init_card(int card[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

// Function to print a bingo card
void print_card(int card[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a card has won
int check_win(int card[MAX_ROWS][MAX_COLS]) {
    int rows_won = 0;
    int cols_won = 0;

    // Check rows
    for (int i = 0; i < MAX_ROWS; i++) {
        int sum = 0;
        for (int j = 0; j < MAX_COLS; j++) {
            sum += card[i][j];
        }
        if (sum == 15) {
            rows_won++;
        }
    }

    // Check columns
    for (int j = 0; j < MAX_COLS; j++) {
        int sum = 0;
        for (int i = 0; i < MAX_ROWS; i++) {
            sum += card[i][j];
        }
        if (sum == 15) {
            cols_won++;
        }
    }

    // Check diagonals
    int diag_sum = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        diag_sum += card[i][i];
    }
    if (diag_sum == 15) {
        rows_won++;
    }

    diag_sum = 0;
    for (int i = 0; i < MAX_COLS; i++) {
        diag_sum += card[i][MAX_COLS - 1 - i];
    }
    if (diag_sum == 15) {
        rows_won++;
    }

    return rows_won + cols_won;
}

// Function to generate a random bingo card
int main() {
    srand(time(NULL));

    int card[MAX_ROWS][MAX_COLS];
    init_card(card);
    print_card(card);

    int win_count = 0;

    while (win_count < MAX_CARDS) {
        int num = rand() % 75 + 1;
        printf("Number called: %d\n", num);

        int row = 0;
        int col = 0;
        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                if (card[i][j] == num) {
                    row = i;
                    col = j;
                    break;
                }
            }
        }

        if (row!= 0 && col!= 0) {
            card[row][col] = 0;
            win_count = check_win(card);
            print_card(card);
        }
    }

    return 0;
}