//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define DROPS 1000

int board[SIZE][SIZE];
int num_filled;

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void draw_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == 1) count++;
    if (x < SIZE-1 && board[x+1][y] == 1) count++;
    if (y > 0 && board[x][y-1] == 1) count++;
    if (y < SIZE-1 && board[x][y+1] == 1) count++;
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (board[x][y] == 0 && count_neighbors(x, y) == 1) {
            board[x][y] = 1;
            num_filled++;
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    for (int i = 0; i < 10; i++) {
        percolate();
        draw_board();
        printf("\nFilled: %d%%\n", (int)((float)num_filled / (SIZE*SIZE) * 100));
    }
    return 0;
}