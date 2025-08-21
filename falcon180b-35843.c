//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBOR_COUNT 8

int board[SIZE][SIZE];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = 0; i < NEIGHBOR_COUNT; i++) {
        int nx = x + i - 1;
        int ny = y + i - 1;
        if (nx >= 0 && ny >= 0 && nx < SIZE && ny < SIZE) {
            count += board[nx][ny];
        }
    }
    return count;
}

void next_generation() {
    int new_board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = count_neighbors(i, j);
            if (board[i][j] == 1 && count < 2) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    init_board();
    print_board();
    int generation = 1;
    while (1) {
        next_generation();
        print_board();
        printf("Generation %d\n", generation++);
        fflush(stdout);
        usleep(100000);
    }
    return 0;
}