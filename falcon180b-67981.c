//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS] = {0};
int next_board[ROWS][COLS] = {0};

void init_board() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y) {
    int count = 0;
    int i, j;

    for(i = -1; i <= 1; i++) {
        for(j = -1; j <= 1; j++) {
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;

            if(i == 0 && j == 0)
                continue;

            if(board[nx][ny] == ALIVE)
                count++;
        }
    }

    next_board[x][y] = (count == 3)? ALIVE : (count > 3? DEAD : board[x][y]);
}

void next_generation() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            count_neighbors(i, j);
        }
    }

    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();

    int generation = 0;
    while(1) {
        print_board();
        next_generation();
        generation++;

        if(generation == 100) {
            break;
        }
    }

    return 0;
}