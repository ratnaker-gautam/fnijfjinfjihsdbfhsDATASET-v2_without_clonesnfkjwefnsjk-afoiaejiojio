//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 5000
#define THRESHOLD 3

int board[HEIGHT][WIDTH];
int drops = 0;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2)? 1 : 0;
        }
    }
}

void draw_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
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
    if (board[x-1][y-1]) count++;
    if (board[x-1][y]) count++;
    if (board[x-1][y+1]) count++;
    if (board[x][y-1]) count++;
    if (board[x][y+1]) count++;
    if (board[x+1][y-1]) count++;
    if (board[x+1][y]) count++;
    if (board[x+1][y+1]) count++;
    return count;
}

void percolate(int x, int y) {
    if (board[x][y] == 1) {
        drops++;
        board[x][y] = 0;
    }
}

int main() {
    srand(time(NULL));
    init_board();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        percolate(x, y);
    }

    draw_board();

    int total_cells = HEIGHT * WIDTH;
    double percolation_rate = (double)drops / total_cells;

    printf("\n");
    printf("Total Drops: %d\n", drops);
    printf("Percolation Rate: %.2f%%\n", percolation_rate * 100);

    return 0;
}