//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define DROPS 100
#define THRESHOLD 3

int board[HEIGHT][WIDTH];
int drops = 0;
int threshold_reached = 0;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void drop() {
    int x, y;
    do {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    } while (board[y][x] == 1);

    board[y][x] = 1;
    drops++;

    if (drops == DROPS) {
        threshold_reached = 1;
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (y > 0 && board[y-1][x] == 1) {
        count++;
    }
    if (y < HEIGHT-1 && board[y+1][x] == 1) {
        count++;
    }
    if (x > 0 && board[y][x-1] == 1) {
        count++;
    }
    if (x < WIDTH-1 && board[y][x+1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                int count = count_neighbors(j, i);
                if (count < THRESHOLD) {
                    board[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();

    for (int i = 0; i < DROPS; i++) {
        drop();
        print_board();
    }

    if (threshold_reached) {
        printf("Threshold reached!\n");
    } else {
        printf("Threshold not reached.\n");
    }

    return 0;
}