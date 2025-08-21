//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBOURS 8

int board[SIZE][SIZE];
int next_board[SIZE][SIZE];

void init_board() {
    srand(time(NULL));
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbours(int x, int y) {
    int count = 0;
    for(int i = -1; i <= 1; i++) {
        for(int j = -1; j <= 1; j++) {
            if(i == 0 && j == 0)
                continue;
            count += board[(x+i+SIZE)%SIZE][(y+j+SIZE)%SIZE];
        }
    }
    return count;
}

void next_generation() {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            int neighbours = count_neighbours(i, j);
            if(board[i][j] == 1 && (neighbours < 2 || neighbours > 3)) {
                next_board[i][j] = 0;
            } else if(board[i][j] == 0 && neighbours == 3) {
                next_board[i][j] = 1;
            } else {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

void copy_board(int source[SIZE][SIZE], int destination[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            destination[i][j] = source[i][j];
        }
    }
}

int main() {
    init_board();
    print_board();
    for(int i = 0; i < 10; i++) {
        next_generation();
        copy_board(board, next_board);
        print_board();
        sleep(1);
    }
    return 0;
}