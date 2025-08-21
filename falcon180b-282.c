//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define INIT_POPULATION 50

int board[SIZE][SIZE];

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x - 1][y] == 1) {
        count++;
    }
    if (x < SIZE - 1 && board[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y - 1] == 1) {
        count++;
    }
    if (y < SIZE - 1 && board[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1 && neighbors < 2) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int i, j;
    for (i = 0; i < INIT_POPULATION; i++) {
        board[rand() % SIZE][rand() % SIZE] = 1;
    }
    int generation = 0;
    while (1) {
        printf("Generation %d\n", generation);
        print_board();
        next_generation();
        generation++;
        usleep(100000);
    }
    return 0;
}