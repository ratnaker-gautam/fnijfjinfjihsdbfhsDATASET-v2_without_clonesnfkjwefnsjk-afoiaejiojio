//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define DROPS 200
#define POROSITY 0.5

int board[HEIGHT][WIDTH]; // Initialize the board to be all walls
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 1; // 1 represents a wall
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[y][x-1] == 0) count++; // Left neighbor
    if (x < WIDTH-1 && board[y][x+1] == 0) count++; // Right neighbor
    if (y > 0 && board[y-1][x] == 0) count++; // Top neighbor
    if (y < HEIGHT-1 && board[y+1][x] == 0) count++; // Bottom neighbor
    return count;
}

void percolation() {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (board[y][x] == 1) {
            board[y][x] = 0; // Open the site
        }
    }
}

int main() {
    init_board();
    percolation();
    print_board();
    return 0;
}