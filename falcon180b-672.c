//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BALLS 75

void create_card(int card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            card[i][j] = rand() % NUM_BALLS + 1;
        }
    }
}

void print_card(int card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int check_line(int card[ROWS][COLS], int row, int col) {
    int i;
    for (i = 0; i < COLS; i++) {
        if (card[row][i]!= card[row][col]) {
            return 0;
        }
    }
    return 1;
}

int check_col(int card[ROWS][COLS], int row, int col) {
    int i;
    for (i = 0; i < ROWS; i++) {
        if (card[i][col]!= card[row][col]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int card[ROWS][COLS];
    int i, j, k;

    srand(time(NULL));
    create_card(card);
    print_card(card);

    int num_balls_drawn = 0;
    while (num_balls_drawn < NUM_BALLS) {
        int ball = rand() % NUM_BALLS + 1;
        printf("Ball %d drawn\n", ball);

        int row = 0, col = 0;
        while (row < ROWS && col < COLS) {
            if (card[row][col] == ball) {
                printf("Hit at (%d,%d)\n", row, col);
                card[row][col] = 0;
                if (check_line(card, row, col)) {
                    printf("Line hit!\n");
                }
                if (check_col(card, row, col)) {
                    printf("Column hit!\n");
                }
                row++;
                col = 0;
            } else {
                col++;
            }
        }

        num_balls_drawn++;
    }

    return 0;
}