//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of sites
#define M 100 // number of attempts

int board[N][N]; // the board
int count = 0; // number of open sites

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

void percolate() {
    int i, j, k;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                if (i > 0 && board[i-1][j] == 1) {
                    board[i][j] = 0;
                    board[i-1][j] = 0;
                    count--;
                }
                if (i < N-1 && board[i+1][j] == 1) {
                    board[i][j] = 0;
                    board[i+1][j] = 0;
                    count--;
                }
                if (j > 0 && board[i][j-1] == 1) {
                    board[i][j] = 0;
                    board[i][j-1] = 0;
                    count--;
                }
                if (j < N-1 && board[i][j+1] == 1) {
                    board[i][j] = 0;
                    board[i][j+1] = 0;
                    count--;
                }
            }
        }
    }
}

void add_site() {
    int i, j;
    do {
        i = rand() % N;
        j = rand() % N;
    } while (board[i][j] == 1);
    board[i][j] = 1;
    count++;
}

int main() {
    int i, j;
    srand(time(NULL));
    init();
    for (i = 0; i < M; i++) {
        add_site();
    }
    printf("Percolation threshold: %d\n", N*N/2);
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    return 0;
}