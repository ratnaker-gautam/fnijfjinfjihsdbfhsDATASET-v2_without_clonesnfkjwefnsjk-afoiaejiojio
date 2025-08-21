//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 20
#define NUM_CARS 100
#define SPEED 1
#define DELAY 100

void init_board(char board[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = '.';
        }
    }
}

void draw_board(const char board[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void add_car(char board[NUM_ROWS][NUM_COLS], int row, int col) {
    board[row][col] = 'C';
}

void move_cars(char board[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board[i][j] == 'C') {
                if (j < NUM_COLS - 1 && board[i][j + 1] == '.') {
                    board[i][j] = '.';
                    board[i][j + 1] = 'C';
                } else if (i < NUM_ROWS - 1 && board[i + 1][j] == '.') {
                    board[i][j] = '.';
                    board[i + 1][j] = 'C';
                } else {
                    board[i][j] = '.';
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    char board[NUM_ROWS][NUM_COLS];
    init_board(board);

    int cars_added = 0;
    while (cars_added < NUM_CARS) {
        int row = rand() % NUM_ROWS;
        int col = rand() % NUM_COLS;
        if (board[row][col] == '.') {
            add_car(board, row, col);
            cars_added++;
        }
    }

    draw_board(board);

    while (1) {
        move_cars(board);
        draw_board(board);
        usleep(DELAY * 1000);
    }

    return 0;
}