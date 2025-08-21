//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int board[SIZE][SIZE]; // the game board

// function to initialize the game board
void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// function to print the game board
void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

// function to count the number of live neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i == 0 && j == 1) || (i == 0 && j == -1) || (i == 1 && j == 0) || (i == -1 && j == 0)) {
                if (board[(x + i) % SIZE][(y + j) % SIZE] == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

// function to update the game board
void update_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    board[i][j] = 0;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

// function to simulate one generation of the game
void simulate_generation() {
    print_board();
    update_board();
}

int main() {
    srand(time(NULL));
    init_board();
    while (1) {
        simulate_generation();
        printf("\nPress enter to simulate the next generation or any other key to quit.\n");
        char ch = getchar();
        if (ch!= '\n') {
            break;
        }
    }
    return 0;
}