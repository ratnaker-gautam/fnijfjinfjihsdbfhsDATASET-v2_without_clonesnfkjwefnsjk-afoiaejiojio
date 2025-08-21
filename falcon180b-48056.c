//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 30
#define RAND_MAX 1000

void init_board(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation(int board[SIZE][SIZE]) {
    int new_board[SIZE][SIZE];
    int i, j, k;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            int num_neighbors = 0;
            if(i > 0 && board[i-1][j] == 1) {
                num_neighbors++;
            }
            if(i < SIZE-1 && board[i+1][j] == 1) {
                num_neighbors++;
            }
            if(j > 0 && board[i][j-1] == 1) {
                num_neighbors++;
            }
            if(j < SIZE-1 && board[i][j+1] == 1) {
                num_neighbors++;
            }
            if(num_neighbors == 3) {
                new_board[i][j] = 1;
            } else if(num_neighbors == 2 && board[i][j] == 1) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }
        }
    }
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    init_board(board);
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    for(i = 0; i < 10; i++) {
        next_generation(board);
        print_board(board);
    }
    return 0;
}