//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80

// Define the struct for each cell
typedef struct {
    int x;
    int y;
    int age;
    int alive;
} Cell;

// Create the game board
Cell board[HEIGHT][WIDTH];

// Initialize the game board with random cells
void initBoard() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j].x = i;
            board[i][j].y = j;
            board[i][j].age = 0;
            board[i][j].alive = rand() % 2;
        }
    }
}

// Print the game board
void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j].alive) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Count the number of alive neighbors for a given cell
int countNeighbors(Cell cell) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;

            int x = cell.x + i;
            int y = cell.y + j;

            if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && board[x][y].alive) {
                count++;
            }
        }
    }

    return count;
}

// Update the game board
void updateBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board[i][j]);

            if (board[i][j].alive) {
                if (neighbors < 2 || neighbors > 3) {
                    board[i][j].alive = 0;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j].alive = 1;
                }
            }

            board[i][j].age++;
        }
    }
}

// Main game loop
int main() {
    initBoard();

    while (1) {
        printBoard();
        updateBoard();
        usleep(100000);
    }

    return 0;
}