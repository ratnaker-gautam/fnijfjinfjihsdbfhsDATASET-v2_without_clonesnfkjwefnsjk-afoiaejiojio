//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define ROWS (HEIGHT - 2)
#define COLS (WIDTH - 2)

char board[HEIGHT][WIDTH];
char next_board[HEIGHT][WIDTH];

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
}

void print_board(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if (board[ny][nx] == '#') {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (neighbors < 2 || neighbors > 3) {
                next_board[i][j] = '.';
            } else if (neighbors == 3) {
                next_board[i][j] = '#';
            } else {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

void swap_boards() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();

    while (1) {
        print_board(board);
        next_generation();
        swap_boards();
        usleep(100000);
    }

    return 0;
}