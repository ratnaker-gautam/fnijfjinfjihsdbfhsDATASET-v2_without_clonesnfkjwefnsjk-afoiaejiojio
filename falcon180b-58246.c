//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define M (N*N)
#define TRUE 1
#define FALSE 0
#define MAX_TRY 1000000

int board[N][N];
int mark[N][N][N];
int try, ret;

void init() {
    int i, j;
    for(i = 0; i < N; i++) {
        for(j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

void try_num(int x, int y, int num) {
    int i;
    if(y == N) {
        y = 0;
        x++;
    }
    if(x == N) {
        if(y == N)
            return;
        x = 0;
    }
    if(board[x][y]!= 0)
        return;
    board[x][y] = num;
    if(y == N - 1) {
        try++;
        if(try == M) {
            printf("Solved!\n");
            for(i = 0; i < N; i++) {
                for(int j = 0; j < N; j++) {
                    printf("%d ", board[i][j]);
                }
                printf("\n");
            }
            exit(0);
        }
    } else {
        try_num(x, y + 1, num + 1);
    }
}

void solve() {
    int i, j, x, y, num;
    srand(time(NULL));
    init();
    ret = 0;
    for(i = 0; i < N; i++) {
        x = rand() % N;
        y = rand() % N;
        if(y == 0 && x > 0)
            x--;
        if(board[x][y] == 0) {
            try_num(x, y, 1);
        }
    }
}

int main() {
    solve();
    return 0;
}