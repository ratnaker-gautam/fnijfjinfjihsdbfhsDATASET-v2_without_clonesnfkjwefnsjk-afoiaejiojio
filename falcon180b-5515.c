//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define POPULATION 150
#define NEIGHBOURS 8

int board[HEIGHT][WIDTH];
int next_board[HEIGHT][WIDTH];
int count = 0;

void init_board() {
    srand(time(NULL));
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void count_neighbours(int x, int y) {
    int count = 0;
    for(int i = -1; i <= 1; i++) {
        for(int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if(nx >= 0 && ny >= 0 && nx < HEIGHT && ny < WIDTH) {
                if(board[nx][ny] == 1) {
                    count++;
                }
            }
        }
    }
    next_board[x][y] = count;
}

void next_generation() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            int count = 0;
            if(board[i][j] == 1) {
                count_neighbours(i, j);
                if(next_board[i][j] == 2 || next_board[i][j] == 3) {
                    next_board[i][j] = 1;
                } else {
                    next_board[i][j] = 0;
                }
            } else {
                count_neighbours(i, j);
                if(next_board[i][j] == 3) {
                    next_board[i][j] = 1;
                } else {
                    next_board[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    init_board();
    int generation = 0;
    while(1) {
        print_board();
        next_generation();
        generation++;
        if(generation == 10) {
            break;
        }
    }
    return 0;
}