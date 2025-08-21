//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 50

// Function to print the board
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

// Function to count the number of live neighbors
int count_neighbors(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    int i, j;
    for(i = -1; i <= 1; i++) {
        for(j = -1; j <= 1; j++) {
            if((i!= 0 || j!= 0) && board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the board
void update_board(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(board, i, j);
            if(neighbors < 2) {
                board[i][j] = 0;
            } else if(neighbors > 3) {
                board[i][j] = 0;
            } else {
                board[i][j] = 1;
            }
        }
    }
}

// Function to initialize the board
void init_board(int board[SIZE][SIZE]) {
    int i, j;
    srand(time(NULL));
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    init_board(board);
    int i, j;
    while(1) {
        print_board(board);
        system("clear");
        for(i = 0; i < SIZE; i++) {
            for(j = 0; j < SIZE; j++) {
                board[i][j] = count_neighbors(board, i, j);
            }
        }
        update_board(board);
    }
    return 0;
}