//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30

// Function to print the board
void print_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to initialize the board with random values
void init_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to count the number of live neighbors
int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < HEIGHT) && (y + j >= 0 && y + j < WIDTH)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

// Function to update the board
void update_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (neighbors == 3) {
                board[i][j] = 1;
            } else if (neighbors > 3) {
                board[i][j] = 0;
            } else if (neighbors < 2) {
                board[i][j] = 0;
            }
        }
    }
}

// Function to run the game for a specified number of generations
void game_of_life(int board[HEIGHT][WIDTH], int num_generations) {
    srand(time(NULL));
    init_board(board);
    printf("Initial board:\n");
    print_board(board);
    for (int i = 0; i < num_generations; i++) {
        printf("\nGeneration %d:\n", i + 1);
        print_board(board);
        update_board(board);
    }
}

int main() {
    int board[HEIGHT][WIDTH];
    int num_generations = 10;
    game_of_life(board, num_generations);
    return 0;
}