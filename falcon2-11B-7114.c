//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_BALLS 75
typedef struct {
    int row;
    int col;
    int num;
} ball;
typedef struct {
    int row[NUM_ROWS];
    int col[NUM_ROWS];
} bingo_board;
int main() {
    srand(time(NULL));
    ball balls[NUM_BALLS];
    bingo_board board;
    for (int i = 0; i < NUM_ROWS; i++) {
        board.row[i] = 0;
    }
    for (int i = 0; i < NUM_COLS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            board.col[j] = rand() % NUM_ROWS;
        }
    }
    printf("Bingo board:\n");
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            printf("%d ", board.row[i] + j);
        }
        printf("\n");
    }
    printf("\n");
    for (int i = 0; i < NUM_BALLS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            int row = rand() % NUM_ROWS;
            int col = rand() % NUM_ROWS;
            while (board.row[row] == 0 && board.col[col] == 0) {
                row = rand() % NUM_ROWS;
                col = rand() % NUM_ROWS;
            }
            balls[i].row = row;
            balls[i].col = col;
            balls[i].num = rand() % NUM_ROWS + 1;
            board.row[row] = balls[i].num;
            board.col[col] = balls[i].num;
        }
        for (int j = 0; j < NUM_COLS; j++) {
            int row = balls[i].row;
            int col = balls[i].col;
            printf("%d %d %d\n", row, col, balls[i].num);
        }
        printf("\n");
    }
    printf("Game over.\n");
    return 0;
}