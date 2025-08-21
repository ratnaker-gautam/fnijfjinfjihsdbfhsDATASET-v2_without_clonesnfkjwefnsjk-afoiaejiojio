//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 500

int board[HEIGHT][WIDTH];
int num_filled;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (board[x - 1][y] == 1) {
        count++;
    }
    if (board[x + 1][y] == 1) {
        count++;
    }
    if (board[x][y - 1] == 1) {
        count++;
    }
    if (board[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (board[x][y] == 0 && rand() % 2 == 1) {
            board[x][y] = 1;
            num_filled++;
        }
    }
}

int main() {
    init_board();
    print_board();
    percolate();
    print_board();
    printf("Number of filled spaces: %d\n", num_filled);
    return 0;
}