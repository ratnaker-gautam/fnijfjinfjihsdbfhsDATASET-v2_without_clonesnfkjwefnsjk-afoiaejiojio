//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int board[SIZE][SIZE];
int num_filled;

void init() {
    srand(time(NULL));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            board[i][j] = 0;
        }
    }
    num_filled = 0;
}

void display() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void check_neighbors(int x, int y) {
    if(x > 0 && board[x-1][y] == 1) {
        board[x-1][y] = 2;
        num_filled++;
    }
    if(x < SIZE-1 && board[x+1][y] == 1) {
        board[x+1][y] = 2;
        num_filled++;
    }
    if(y > 0 && board[x][y-1] == 1) {
        board[x][y-1] = 2;
        num_filled++;
    }
    if(y < SIZE-1 && board[x][y+1] == 1) {
        board[x][y+1] = 2;
        num_filled++;
    }
}

int main() {
    init();
    int x, y;
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(rand() % 2 == 0) {
                board[i][j] = 1;
                num_filled++;
            }
        }
    }
    display();
    while(num_filled > 0) {
        int count = 0;
        for(int i=0; i<SIZE; i++) {
            for(int j=0; j<SIZE; j++) {
                if(board[i][j] == 1) {
                    count++;
                }
            }
        }
        if(count == 0) {
            break;
        }
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if(board[x][y] == 1) {
            check_neighbors(x, y);
        }
    }
    display();
    return 0;
}