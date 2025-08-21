//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define M 9

int puzzle[N][M];
int flag[N][M];
int solution[N][M];

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            puzzle[i][j] = rand() % 9 + 1;
        }
    }
}

void print_puzzle() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

void print_solution() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }
}

void solve() {
    int i, j, k, l, count = 0;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (puzzle[i][j] == 0) {
                for (k = 1; k <= 9; k++) {
                    if (flag[i][k] == 0 && flag[j][k] == 0) {
                        puzzle[i][j] = k;
                        flag[i][k] = 1;
                        flag[j][k] = 1;
                        count++;
                        break;
                    }
                }
            }
        }
    }
    if (count == 0) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < M; j++) {
                solution[i][j] = puzzle[i][j];
            }
        }
        print_solution();
    } else {
        solve();
    }
}

int main() {
    srand(time(NULL));
    init();
    print_puzzle();
    solve();
    return 0;
}