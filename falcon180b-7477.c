//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void init(int board[][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print(int board[][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

void next(int board[][SIZE]) {
    int i, j, count;
    int next[SIZE][SIZE];
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            count = 0;
            if(i > 0 && board[i-1][j] == 1) {
                count++;
            }
            if(j > 0 && board[i][j-1] == 1) {
                count++;
            }
            if(i < SIZE-1 && board[i+1][j] == 1) {
                count++;
            }
            if(j < SIZE-1 && board[i][j+1] == 1) {
                count++;
            }
            if(count == 2 || count == 3) {
                next[i][j] = 1;
            } else if(count!= 0) {
                next[i][j] = 0;
            } else {
                next[i][j] = board[i][j];
            }
        }
    }
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = next[i][j];
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    int i, j;
    srand(time(NULL));
    init(board);
    for(i = 0; i < 10; i++) {
        print(board);
        next(board);
        usleep(500000);
    }
    return 0;
}