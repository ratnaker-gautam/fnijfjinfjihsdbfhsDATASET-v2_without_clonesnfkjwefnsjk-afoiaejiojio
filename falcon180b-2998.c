//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

#define W 6
#define B 3
#define E 1
#define S 5

int board[N][N];

void init_board() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return 0;
    }
    return 1;
}

void percolate() {
    int i, j, k, l, count = 0;
    int dx[4] = {0, 1, 0, -1};
    int dy[4] = {1, 0, -1, 0};

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                for (k = 0; k < 4; k++) {
                    l = i + dx[k];
                    if (is_valid(l, j + dy[k]) && board[l][j + dy[k]] == 0) {
                        board[l][j + dy[k]] = 1;
                        count++;
                    }
                }
            }
        }
    }
}

int main() {
    int i, j;
    srand(time(NULL));

    init_board();

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (rand() % 2 == 1) {
                board[i][j] = 1;
            }
        }
    }

    printf("Initial board:\n");
    print_board();

    percolate();

    printf("Final board:\n");
    print_board();

    return 0;
}