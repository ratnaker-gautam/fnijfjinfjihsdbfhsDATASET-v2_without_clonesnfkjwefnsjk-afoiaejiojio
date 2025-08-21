//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            board[i][j] = rand() % 2; // Randomly populate the board
}

void print_board(int board[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1)
                printf("▓ "); // Live cell
            else
                printf("░ "); // Dead cell
        }
        printf("\n");
    }
}

int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++)
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int new_x = (x + i + HEIGHT) % HEIGHT;
            int new_y = (y + j + WIDTH) % WIDTH; // Wrap around
            count += board[new_x][new_y];
        }
    return count;
}

void update_board(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == 1) {
                new_board[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                new_board[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
    
    // Copy new_board into board
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            board[i][j] = new_board[i][j];
}

int main() {
    srand(time(NULL));
    int board[HEIGHT][WIDTH];
    
    initialize_board(board);
    
    while (1) {
        print_board(board);
        update_board(board);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}