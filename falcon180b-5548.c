//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 100

int board[MAX][MAX];
int top, bottom;
int count;

void init() {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            board[i][j] = 0;
        }
    }
    top = 0;
    bottom = MAX - 1;
    count = 0;
}

void show() {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k, l;
    int flag = 0;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (board[i][j] == 1) {
                flag = 1;
            }
        }
    }
    if (flag == 0) {
        return;
    }
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (board[i][j] == 1) {
                k = rand() % 3 - 1 + i;
                l = rand() % 3 - 1 + j;
                if ((k >= 0 && k < MAX && board[k][l] == 0) ||
                    (l >= 0 && l < MAX && board[k][l] == 0)) {
                    board[k][l] = 1;
                    board[i][j] = 0;
                    count++;
                }
            }
        }
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init();
    for (i = 0; i < MAX; i++) {
        board[i][0] = 1;
    }
    for (j = 0; j < MAX; j++) {
        board[MAX - 1][j] = 1;
    }
    show();
    while (1) {
        percolate();
        show();
        if (count == 0) {
            printf("No more percolation\n");
            break;
        }
    }
    return 0;
}