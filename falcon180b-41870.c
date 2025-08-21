//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define ALIVE 1
#define DEAD 0
#define NEIGHBOR_COUNT 8

int board[ROWS][COLS];
int next_board[ROWS][COLS];

void initialize_board() {
    srand(time(NULL));
    for(int i = 0; i < ROWS; ++i)
        for(int j = 0; j < COLS; ++j)
            board[i][j] = rand() % 2;
}

void print_board() {
    for(int i = 0; i < ROWS; ++i) {
        for(int j = 0; j < COLS; ++j) {
            if(board[i][j] == ALIVE)
                printf("* ");
            else
                printf("- ");
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y) {
    int count = 0;
    for(int i = -1; i <= 1; ++i)
        for(int j = -1; j <= 1; ++j)
            if((i!= 0 || j!= 0) && (x + i >= 0 && x + i < ROWS && y + j >= 0 && y + j < COLS))
                count += board[x + i][y + j];
    next_board[x][y] = (count == 3)? ALIVE : (count == 2)? board[x][y] : DEAD;
}

void evolve_board() {
    for(int i = 0; i < ROWS; ++i)
        for(int j = 0; j < COLS; ++j)
            count_neighbors(i, j);

    for(int i = 0; i < ROWS; ++i)
        for(int j = 0; j < COLS; ++j)
            board[i][j] = next_board[i][j];
}

int main() {
    initialize_board();
    int iterations = 0;
    while(iterations < 100) {
        print_board();
        ++iterations;
        evolve_board();
        usleep(100000);
    }
    return 0;
}