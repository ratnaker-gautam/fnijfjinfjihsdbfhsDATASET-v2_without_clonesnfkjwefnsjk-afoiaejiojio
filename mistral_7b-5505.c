//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} point;

bool is_valid_point(int board[HEIGHT][WIDTH], int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void print_board(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%d ", board[y][x]);
        }
        printf("\n");
    }
}

bool percolate(int board[HEIGHT][WIDTH], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return false;
    }

    if (board[y][x] == 1) {
        return false;
    }

    board[y][x] = 1;

    for (point p = {x - 1, y}; is_valid_point(board, p.x, p.y); p.x--) {
        if (percolate(board, p.x, p.y)) {
            return true;
        }
    }

    for (point p = {x + 1, y}; is_valid_point(board, p.x, p.y); p.x++) {
        if (percolate(board, p.x, p.y)) {
            return true;
        }
    }

    for (point p = {x, y - 1}; is_valid_point(board, p.x, p.y); p.y--) {
        if (percolate(board, p.x, p.y)) {
            return true;
        }
    }

    for (point p = {x, y + 1}; is_valid_point(board, p.x, p.y); p.y++) {
        if (percolate(board, p.x, p.y)) {
            return true;
        }
    }

    return false;
}

int main() {
    srand(time(NULL));

    int board[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            board[y][x] = rand() % 2;
        }
    }

    int source_x = rand() % WIDTH;
    int source_y = rand() % HEIGHT;

    printf("Initial board:\n");
    print_board(board);

    percolate(board, source_x, source_y);

    printf("\nBoard after percolation:\n");
    print_board(board);

    return 0;
}