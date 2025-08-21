//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 500
#define THRESHOLD 3

int board[HEIGHT][WIDTH];
int drops = 0;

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
    if (x > 0 && board[x - 1][y] == 1) {
        count++;
    }
    if (x < HEIGHT - 1 && board[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y - 1] == 1) {
        count++;
    }
    if (y < WIDTH - 1 && board[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    int i, j;
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return;
    }
    if (board[x][y] == 0) {
        board[x][y] = 1;
        drops++;
    } else if (board[x][y] == 1 && count_neighbors(x, y) < THRESHOLD) {
        board[x][y] = 0;
        drops--;
    }
    if (drops == 0) {
        printf("Percolation complete after %d drops.\n", DROPS);
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int i, j;
    for (i = 0; i < DROPS; i++) {
        j = rand() % HEIGHT;
        percolate(j, rand() % WIDTH);
    }
    print_board();
    return 0;
}