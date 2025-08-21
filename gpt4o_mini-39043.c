//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initialize_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int num, column_mins[5] = {1, 16, 31, 46, 61};
    int column_maxs[5] = {15, 30, 45, 60, 75};

    for (int col = 0; col < BINGO_SIZE; col++) {
        bool used[MAX_NUMBER + 1] = {false};

        for (int row = 0; row < BINGO_SIZE; row++) {
            do {
                num = rand() % (column_maxs[col] - column_mins[col] + 1) + column_mins[col];
            } while (used[num]);

            used[num] = true;
            card[row][col] = num;
        }
    }
    card[2][2] = 0; // Free space in the middle
}

void print_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\n  B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        printf(" ");
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0)
                printf(" *  ");
            else
                printf("%2d  ", card[row][col]);
        }
        printf("\n");
    }
}

void mark_card(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark it as 0 for marked
                return;
            }
        }
    }
}

bool check_bingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool row_bingo = true, col_bingo = true;

        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0) row_bingo = false;
            if (card[j][i] != 0) col_bingo = false;
        }
        
        if (row_bingo || col_bingo) return true;
    }

    // Check diagonals
    bool diag1_bingo = true, diag2_bingo = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diag1_bingo = false;
        if (card[i][BINGO_SIZE - 1 - i] != 0) diag2_bingo = false;
    }
    return diag1_bingo || diag2_bingo;
}

int main() {
    srand(time(NULL));
    int bingo_card[BINGO_SIZE][BINGO_SIZE] = {0};
    int number_drawn;
    bool game_over = false;

    initialize_card(bingo_card);
    printf("Your Bingo Card:\n");
    print_card(bingo_card);

    while (!game_over) {
        number_drawn = rand() % MAX_NUMBER + 1;
        printf("\nNumber drawn: %d\n", number_drawn);
        mark_card(bingo_card, number_drawn);
        print_card(bingo_card);
        
        if (check_bingo(bingo_card)) {
            printf("\nBINGO! You win!\n");
            game_over = true;
        }
        
        // Simulate a short pause between draws
        getchar(); // Wait for user input to continue
    }

    return 0;
}