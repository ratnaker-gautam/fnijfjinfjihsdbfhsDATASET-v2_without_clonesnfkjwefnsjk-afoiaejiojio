//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 30
#define HEIGHT 20
#define SITE_EMPTY 0
#define SITE_FULL 1

typedef struct {
    int x, y;
} point;

point directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

bool is_valid_point(int board[HEIGHT][WIDTH], int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

bool percolate(int board[HEIGHT][WIDTH], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return false;
    }

    if (board[y][x] == SITE_EMPTY) {
        board[y][x] = SITE_FULL;
        for (int i = 0; i < 4; i++) {
            int nx = x + directions[i].x;
            int ny = y + directions[i].y;
            if (is_valid_point(board, nx, ny) && percolate(board, nx, ny)) {
                return true;
            }
        }
        return false;
    }

    return false;
}

void print_board(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(SITE_EMPTY == board[y][x] ? " . " : " F ");
        }
        printf("\n");
    }
}

void random_site_fill(int board[HEIGHT][WIDTH]) {
    int x, y;

    do {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    } while (board[y][x] != SITE_EMPTY);

    board[y][x] = SITE_FULL;
}

int main() {
    srand(time(NULL));
    int board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT * WIDTH; i++) {
        random_site_fill(board);
    }

    printf("Initial state:\n");
    print_board(board);

    int x, y;
    bool simulation_running = true;

    while (simulation_running) {
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (board[y][x] == SITE_EMPTY && percolate(board, x, y)) {
                    board[y][x] = SITE_FULL;
                    simulation_running = false;
                    break;
                }
            }

            if (!simulation_running) {
                break;
            }
        }
    }

    printf("Final state:\n");
    print_board(board);

    return 0;
}