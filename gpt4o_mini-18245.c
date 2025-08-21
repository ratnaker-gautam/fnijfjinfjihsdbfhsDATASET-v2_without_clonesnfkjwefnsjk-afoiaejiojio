//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void print_board(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board[y][x] == 1)
                printf("■");
            else
                printf("□");
        }
        printf("\n");
    }
    printf("\n");
}

void initialize_board(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2; // Randomly fill the board with 0s and 1s
        }
    }
}

int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue; // Skip the cell itself
            int new_x = x + j;
            int new_y = y + i;
            if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                count += board[new_y][new_x];
            }
        }
    }
    return count;
}

void update_board(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(board, x, y);
            if (board[y][x] == 1) {
                // Rule 1 or Rule 3: Any live cell with two or three live neighbors survives
                new_board[y][x] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                // Rule 4: Any dead cell with exactly three live neighbors becomes a live cell
                new_board[y][x] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy new_board to board
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = new_board[y][x];
        }
    }
}

int main() {
    srand(time(0));
    int board[HEIGHT][WIDTH];
    
    initialize_board(board);
    
    while (1) {
        print_board(board);
        update_board(board);
        usleep(200000); // Sleep for 200ms
        system("clear"); // Clear the terminal screen for the next generation
    }

    return 0;
}