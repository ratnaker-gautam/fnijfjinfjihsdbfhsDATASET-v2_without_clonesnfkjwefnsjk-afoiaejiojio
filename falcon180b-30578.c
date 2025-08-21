//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define POPULATION 200

int board[HEIGHT][WIDTH];

void init_board() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < HEIGHT) && (y + j >= 0 && y + j < WIDTH)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            } else if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    init_board();
    int generations = 0;
    while (generations < 100) {
        print_board();
        next_generation();
        generations++;
        usleep(100000);
    }
    return 0;
}