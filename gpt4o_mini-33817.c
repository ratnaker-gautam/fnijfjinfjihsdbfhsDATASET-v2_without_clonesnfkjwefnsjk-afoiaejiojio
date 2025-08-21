//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void generate_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int col_ranges[5][2] = {{1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75}};
    for (int col = 0; col < BINGO_SIZE; col++) {
        int numbers[15] = {0};
        for (int i = 0; i < 15; i++) {
            numbers[i] = col_ranges[col][0] + i;
        }
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (col == 2 && row == 2) {
                card[row][col] = 0; // Free space
            } else {
                int num_index = rand() % (15 - row);
                card[row][col] = numbers[num_index];
                numbers[num_index] = numbers[14 - row]; // Remove the selected number
            }
        }
    }
}

void print_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

void call_random_number(int *called_numbers, int *num_count) {
    int num;
    do {
        num = rand() % (MAX_NUMBER) + 1;
    } while (called_numbers[num]);
    called_numbers[num] = 1;
    (*num_count)++;
    printf("Called number: %d\n", num);
}

bool check_bingo(int card[BINGO_SIZE][BINGO_SIZE], int called_numbers[MAX_NUMBER + 1]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool row_bingo = true, col_bingo = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0 && !called_numbers[card[i][j]]) {
                row_bingo = false;
            }
            if (card[j][i] != 0 && !called_numbers[card[j][i]]) {
                col_bingo = false;
            }
        }
        if (row_bingo || col_bingo) return true;
    }

    // Check diagonals
    bool diag1_bingo = true, diag2_bingo = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0 && !called_numbers[card[i][i]]) diag1_bingo = false;
        if (card[i][BINGO_SIZE - 1 - i] != 0 && !called_numbers[card[i][BINGO_SIZE - 1 - i]]) diag2_bingo = false;
    }
    return diag1_bingo || diag2_bingo;
}

int main() {
    srand(time(NULL));
    int card[BINGO_SIZE][BINGO_SIZE] = {0};
    int called_numbers[MAX_NUMBER + 1] = {0};
    int num_count = 0;

    // Generate Bingo card
    generate_bingo_card(card);
    print_bingo_card(card);

    char play;
    printf("Do you want to play Bingo? (y/n): ");
    scanf(" %c", &play);

    while (play == 'y') {
        call_random_number(called_numbers, &num_count);
        if (check_bingo(card, called_numbers)) {
            printf("Bingo! You won!\n");
            break;
        }
        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &play);
    }

    printf("Game Over. You called %d numbers.\n", num_count);
    return 0;
}