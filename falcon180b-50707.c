//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 24

void generate_bingo_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            card[i][j] = rand() % MAX_NUMBERS;
        }
    }
}

void print_bingo_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int bingo_card[MAX_ROWS][MAX_COLS];
    generate_bingo_card(bingo_card);
    print_bingo_card(bingo_card);
    int called_numbers[MAX_NUMBERS];
    int called_count = 0;
    int match_count = 0;
    while (called_count < MAX_NUMBERS) {
        int num = rand() % MAX_NUMBERS;
        if (num == 0) {
            num = 1;
        }
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        if (row == 0 && col == 0) {
            row = 1;
            col = 1;
        }
        int found_match = 0;
        for (int i = 0; i < called_count; i++) {
            if (called_numbers[i] == num) {
                found_match = 1;
                break;
            }
        }
        if (!found_match) {
            called_numbers[called_count] = num;
            printf("Called number: %d\n", num);
            called_count++;
        }
        if (bingo_card[row][col] == num) {
            match_count++;
        }
    }
    printf("Match count: %d\n", match_count);
    return 0;
}