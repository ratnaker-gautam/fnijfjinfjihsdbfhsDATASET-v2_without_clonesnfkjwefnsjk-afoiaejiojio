//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void initialize(char board[HEIGHT][WIDTH]);
void display(const char board[HEIGHT][WIDTH]);
void update(char board[HEIGHT][WIDTH]);
int countAliveNeighbors(const char board[HEIGHT][WIDTH], int x, int y);

int main() {
    char board[HEIGHT][WIDTH];

    initialize(board);

    while (1) {
        display(board);
        update(board);
        usleep(200000); // Sleep for 200 milliseconds
        printf("\033[H\033[J"); // Clear screen
    }

    return 0;
}

void initialize(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2) 
                board[i][j] = ALIVE;
            else 
                board[i][j] = DEAD;
        }
    }

    // You can also create some predefined patterns
    board[4][5] = board[4][6] = ALIVE; // Block
    board[5][5] = board[5][6] = ALIVE;
    board[3][4] = board[3][5] = board[3][6] = ALIVE; // Blinker
}

void display(const char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void update(char board[HEIGHT][WIDTH]) {
    char temp[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countAliveNeighbors(board, i, j);
            if (board[i][j] == ALIVE) {
                if (aliveNeighbors < 2 || aliveNeighbors > 3)
                    temp[i][j] = DEAD; // Dies
                else
                    temp[i][j] = ALIVE; // Survives
            } else {
                if (aliveNeighbors == 3)
                    temp[i][j] = ALIVE; // Becomes alive
                else
                    temp[i][j] = DEAD; // Stays dead
            }
        }
    }

    // Copy the temporary board back to the original board
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            board[i][j] = temp[i][j];
}

int countAliveNeighbors(const char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    // Check all 8 surrounding cells
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) 
                continue; // Skip the cell itself

            int newX = x + dx;
            int newY = y + dy;
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                if (board[newX][newY] == ALIVE) 
                    count++;
            }
        }
    }
    return count;
}