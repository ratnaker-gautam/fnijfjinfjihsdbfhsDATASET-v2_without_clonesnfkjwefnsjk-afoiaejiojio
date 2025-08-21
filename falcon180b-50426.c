//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000

int board[HEIGHT][WIDTH];
int drops;

void init_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("#");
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
    if (x < HEIGHT-1 && board[x+1][y] == 1) count++;
    if (y > 0 && board[x][y-1] == 1) count++;
    if (y < WIDTH-1 && board[x][y+1] == 1) count++;
    return count;
}

void percolate(int x, int y) {
    if (board[x][y] == 1) {
        drops--;
        board[x][y] = 0;
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int x, y;
    for (drops = DROPS; drops > 0; drops--) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (board[x][y] == 0 && count_neighbors(x, y) == 1) {
            board[x][y] = 1;
        }
    }
    print_board();
    return 0;
}