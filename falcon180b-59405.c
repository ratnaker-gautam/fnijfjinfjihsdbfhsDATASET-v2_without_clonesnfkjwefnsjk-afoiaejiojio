//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 20
#define H 12
#define N (W*H)

#define EMPTY 0
#define ALIVE 1

int board[N];

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        board[i] = (rand() % 2)? ALIVE : EMPTY;
    }
}

void print() {
    for (int i = 0; i < N; i++) {
        printf("%d ", board[i]);
    }
    printf("\n");
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (i + x) % W;
            int ny = (j + y) % H;
            if ((nx >= 0 && nx < W) && (ny >= 0 && ny < H) && board[ny*W+nx] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    int new_board[N];
    for (int i = 0; i < N; i++) {
        int x = i % W;
        int y = i / W;
        int neighbors = count_neighbors(x, y);
        if (board[i] == ALIVE) {
            if (neighbors < 2) {
                new_board[i] = EMPTY;
            } else if (neighbors > 3) {
                new_board[i] = EMPTY;
            } else {
                new_board[i] = ALIVE;
            }
        } else {
            if (neighbors == 3) {
                new_board[i] = ALIVE;
            } else {
                new_board[i] = EMPTY;
            }
        }
    }
    for (int i = 0; i < N; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    init();
    while (1) {
        print();
        next_generation();
        usleep(100000);
    }
    return 0;
}