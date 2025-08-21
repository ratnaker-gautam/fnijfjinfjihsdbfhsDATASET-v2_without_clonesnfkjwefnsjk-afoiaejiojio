//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            board[i][j] = 0;
}

void print_board(int board[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1)
                printf("■ ");
            else
                printf("· ");
        }
        printf("\n");
    }
}

int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++)
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int new_x = (x + i + HEIGHT) % HEIGHT; // Wrap around vertical
            int new_y = (y + j + WIDTH) % WIDTH; // Wrap around horizontal
            count += board[new_x][new_y];
        }
    return count;
}

void update_board(int board[HEIGHT][WIDTH]) {
    int new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == 1) {
                // Survival conditions
                new_board[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                // Birth conditions
                new_board[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    memcpy(board, new_board, sizeof(new_board));
}

int main() {
    int board[HEIGHT][WIDTH];
    initialize_board(board);

    // Initial pattern: Glider
    board[1][2] = 1;
    board[2][3] = 1;
    board[3][1] = 1;
    board[3][2] = 1;
    board[3][3] = 1;

    while (1) {
        print_board(board);
        update_board(board);
        usleep(200000); // Delay for visibility
    }

    return 0;
}