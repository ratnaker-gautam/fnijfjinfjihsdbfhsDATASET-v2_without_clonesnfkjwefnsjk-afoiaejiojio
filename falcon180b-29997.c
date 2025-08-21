//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int board[SIZE][SIZE];
int top[SIZE];
int bottom[SIZE];
int left[SIZE];
int right[SIZE];
int count = 0;

void init() {
    int i, j;
    srand(time(NULL));
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
    for(i = 1; i < SIZE; i++) {
        top[i] = -1;
        bottom[i] = -1;
        left[i] = -1;
        right[i] = -1;
    }
}

void percolate() {
    int i, j, x, y;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 1) {
                x = i;
                y = j;
                while(x < SIZE && board[x][y] == 1) {
                    x++;
                }
                while(y < SIZE && board[x][y] == 1) {
                    y++;
                }
                while(x >= 0 && board[x][y] == 1) {
                    x--;
                }
                while(y >= 0 && board[x][y] == 1) {
                    y--;
                }
                if(x == i && y == j) {
                    continue;
                }
                if(x < 0 || y < 0 || x >= SIZE || y >= SIZE) {
                    continue;
                }
                if(board[x][y] == 0) {
                    board[x][y] = 1;
                    count++;
                }
                if(top[x] == -1) {
                    top[x] = i;
                }
                if(bottom[x] == -1) {
                    bottom[x] = i;
                }
                if(left[y] == -1) {
                    left[y] = j;
                }
                if(right[y] == -1) {
                    right[y] = j;
                }
            }
        }
    }
}

void printBoard() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    int i;
    for(i = 0; i < 10000; i++) {
        percolate();
    }
    printf("Total sites: %d\n", count);
    printBoard();
    return 0;
}