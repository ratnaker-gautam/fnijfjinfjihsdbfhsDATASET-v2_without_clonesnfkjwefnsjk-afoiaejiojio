//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 20
#define H 10
#define RAND_MAX 100

int board[H][W];

void init_board() {
    int i, j;
    srand(time(NULL));
    for(i = 0; i < H; i++) {
        for(j = 0; j < W; j++) {
            board[i][j] = rand() % RAND_MAX;
        }
    }
}

void print_board() {
    int i, j;
    for(i = 0; i < H; i++) {
        for(j = 0; j < W; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for(int i = -1; i <= 1; i++) {
        for(int j = -1; j <= 1; j++) {
            if(i == 0 && j == 0) {
                continue;
            }
            int nx = (x + i + W) % W;
            int ny = (y + j + H) % H;
            count += board[ny][nx];
        }
    }
    return count;
}

void next_generation() {
    int i, j;
    for(i = 0; i < H; i++) {
        for(j = 0; j < W; j++) {
            int neighbors = count_neighbors(i, j);
            if(neighbors == 3) {
                board[i][j] = 1;
            } else if(neighbors == 2 && board[i][j] == 1) {
                board[i][j] = 1;
            } else if(neighbors < 2 || neighbors > 3) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    init_board();
    printf("Initial board:\n");
    print_board();

    int generations = 0;
    while(1) {
        next_generation();
        printf("\nGeneration %d:\n", ++generations);
        print_board();
        if(generations == 100) {
            break;
        }
    }

    return 0;
}