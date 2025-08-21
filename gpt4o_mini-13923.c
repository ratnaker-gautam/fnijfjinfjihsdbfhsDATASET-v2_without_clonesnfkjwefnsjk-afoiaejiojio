//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            board[i][j] = 0;
}

void print_board(int board[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal for a better visual
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(board[i][j] ? "O " : ". ");
        }
        printf("\n");
    }
}

int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++)
        for (int j = -1; j <= 1; j++)
            if (i == 0 && j == 0)
                continue;
            else if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH)
                count += board[x + i][y + j];
    return count;
}

void update_board(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == 1) {
                new_board[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0; // Live cell rules
            } else {
                new_board[i][j] = (neighbors == 3) ? 1 : 0; // Dead cell rules
            }
        }
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            board[i][j] = new_board[i][j];
}

void generate_pattern(int board[HEIGHT][WIDTH]) {
    // Example initial configuration - Glider
    board[1][2] = 1;
    board[2][3] = 1;
    board[3][1] = 1;
    board[3][2] = 1;
    board[3][3] = 1;
}

int main() {
    int board[HEIGHT][WIDTH];
    initialize_board(board);
    
    // Generate initial pattern
    generate_pattern(board);
    
    while (1) {
        print_board(board);      // Print current state
        update_board(board);     // Update to next generation
        usleep(200000);          // Sleep for a while to create delay (200 ms)
    }
    
    return 0;
}