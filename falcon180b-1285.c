//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define NEIGHBORS 8

int board[SIZE][SIZE];
int next_board[SIZE][SIZE];

void init_board() {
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
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE) && (y + j >= 0 && y + j < SIZE)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = count_neighbors(i, j);
            if (board[i][j] == 1) {
                next_board[i][j] = 1;
            } else {
                next_board[i][j] = 0;
            }
            if (count == 3) {
                next_board[i][j] = 1;
            } else if (count < 2 || count > 3) {
                next_board[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    print_board();

    while (1) {
        next_generation();
        print_board();
        sleep(1);
    }

    return 0;
}