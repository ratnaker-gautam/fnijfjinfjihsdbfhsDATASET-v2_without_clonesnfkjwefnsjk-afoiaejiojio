//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10
#define P 0.5
#define T 0.1
#define D 0.5

int randint(int min, int max);
void init(int board[ROW][COL]);
void display(int board[ROW][COL]);
void percolate(int board[ROW][COL]);

int main() {
    int board[ROW][COL] = {0};
    init(board);
    display(board);
    percolate(board);
    return 0;
}

int randint(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void init(int board[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = randint(0, 1);
        }
    }
}

void display(int board[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (board[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

void percolate(int board[ROW][COL]) {
    int count = 0;
    while (count < 10) {
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (board[i][j] == 0) {
                    int neighbors = 0;
                    if (i > 0 && board[i - 1][j] == 1) {
                        neighbors++;
                    }
                    if (i < ROW - 1 && board[i + 1][j] == 1) {
                        neighbors++;
                    }
                    if (j > 0 && board[i][j - 1] == 1) {
                        neighbors++;
                    }
                    if (j < COL - 1 && board[i][j + 1] == 1) {
                        neighbors++;
                    }
                    if (neighbors > 0) {
                        board[i][j] = 1;
                    }
                }
            }
        }
        count++;
        display(board);
        usleep(T * 1000000);
    }
}