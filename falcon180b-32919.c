//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int board[ROWS][COLS];
int num_drops;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void draw_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    while (count < DROPS) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (board[x][y] == 0 && board[x][y + 1] == 1) {
            board[x][y] = 1;
            board[x][y + 1] = 0;
            count++;
        }
    }
}

int main() {
    init_board();
    printf("Initial board:\n");
    draw_board();

    percolate();

    printf("\nBoard after %d drops:\n", num_drops);
    draw_board();

    return 0;
}