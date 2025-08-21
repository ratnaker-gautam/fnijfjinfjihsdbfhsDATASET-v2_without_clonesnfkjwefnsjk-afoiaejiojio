//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: invasive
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
    system("clear");  // Clear the console for the new generation
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1)
                printf("O ");  // Alive cell
            else
                printf(". ");  // Dead cell
        }
        printf("\n");
    }
}

int count_neighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;  // Skip the cell itself
            int ni = x + i;
            int nj = y + j;
            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                count += board[ni][nj];
            }
        }
    }
    return count;
}

void update_board(int board[HEIGHT][WIDTH]) {
    int temp_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            temp_board[i][j] = board[i][j];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == 1) {
                // Cell is alive
                if (neighbors < 2 || neighbors > 3)
                    temp_board[i][j] = 0;  // Cell dies
            } else {
                // Cell is dead
                if (neighbors == 3)
                    temp_board[i][j] = 1;  // Cell becomes alive
            }
        }
    }
    memcpy(board, temp_board, sizeof(temp_board));
}

int main() {
    int board[HEIGHT][WIDTH];
    initialize_board(board);
    int x, y;

    printf("Welcome to Conway's Game of Life!\n");
    printf("Enter the coordinates of living cells (x y), -1 -1 to finish:\n");

    while (1) {
        scanf("%d %d", &x, &y);
        if (x == -1 && y == -1)
            break;
        if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH)
            board[x][y] = 1;  // Set the cell to alive
        else
            printf("Coordinates out of bounds. Try again.\n");
    }

    while (1) {
        print_board(board);
        update_board(board);
        usleep(500000);  // Sleep for half a second
    }

    return 0;
}