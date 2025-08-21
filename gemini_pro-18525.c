//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define N 20

// Define the number of generations
#define G 100

// Initialize the board with random values
void init_board(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the board
void print_board(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Count the number of neighbors of a cell
int count_neighbors(int board[N][N], int i, int j) {
    int count = 0;
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            if (x == 0 && y == 0) {
                continue;
            }
            if (i + x >= 0 && i + x < N && j + y >= 0 && j + y < N) {
                count += board[i + x][j + y];
            }
        }
    }
    return count;
}

// Update the board according to the rules of the game of life
void update_board(int board[N][N]) {
    int new_board[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    new_board[i][j] = 0;
                } else {
                    new_board[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = 0;
                }
            }
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the board
    int board[N][N];
    init_board(board);

    // Print the initial board
    printf("Initial board:\n");
    print_board(board);

    // Update the board G times
    for (int i = 0; i < G; i++) {
        update_board(board);
    }

    // Print the final board
    printf("Final board:\n");
    print_board(board);

    return 0;
}