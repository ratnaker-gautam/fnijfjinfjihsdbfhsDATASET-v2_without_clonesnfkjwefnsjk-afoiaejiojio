//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBORS 8

// Define the board
char board[SIZE][SIZE];

// Initialize the board with random cells
void init_board() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the board
void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE]) {
                count++;
            }
        }
    }
    return count;
}

// Update the board
void update_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int alive_neighbors = count_neighbors(i, j);
            if (board[i][j]) {
                if (alive_neighbors < 2) {
                    board[i][j] = 0;
                }
            } else {
                if (alive_neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

// Main function
int main() {
    init_board();
    while (1) {
        print_board();
        update_board();
        sleep(1);
    }
    return 0;
}