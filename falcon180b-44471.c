//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int board[N][N];

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void display() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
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
    int count = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No more percolation possible.\n");
        exit(0);
    }
    int x, y;
    do {
        x = rand() % N;
        y = rand() % N;
    } while (board[x][y]!= 0);
    board[x][y] = 1;
}

int main() {
    init();
    display();
    while (1) {
        percolate();
        display();
        usleep(100000);
    }
    return 0;
}