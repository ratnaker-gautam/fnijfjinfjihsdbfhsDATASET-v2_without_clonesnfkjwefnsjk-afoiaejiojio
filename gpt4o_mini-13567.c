//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_board(int board[HEIGHT][WIDTH]);
void print_board(int board[HEIGHT][WIDTH]);
void update_board(int board[HEIGHT][WIDTH]);
int count_neighbors(int board[HEIGHT][WIDTH], int x, int y);

int main() {
    int board[HEIGHT][WIDTH];
    initialize_board(board);
    
    while (1) {
        print_board(board);
        update_board(board);
        usleep(500000); // Sleep for 500ms
        printf("\033[H\033[J"); // Clear screen
    }
    
    return 0;
}

void initialize_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2; // Randomly initialize to 0 or 1
        }
    }
}

void print_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("■ "); // Live cell
            } else {
                printf("□ "); // Dead cell
            }
        }
        printf("\n");
    }
    printf("\n");
}

int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int ni = x + i;
            int nj = y + j;
            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                count += board[ni][nj]; // Count live neighbors
            }
        }
    }
    return count;
}

void update_board(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(board, i, j);
            
            if (board[i][j] == 1) { // Currently alive
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_board[i][j] = 0; // Dies
                } else {
                    new_board[i][j] = 1; // Lives on
                }
            } else { // Currently dead
                if (alive_neighbors == 3) {
                    new_board[i][j] = 1; // Becomes alive
                } else {
                    new_board[i][j] = 0; // Stays dead
                }
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j]; // Update the board
        }
    }
}