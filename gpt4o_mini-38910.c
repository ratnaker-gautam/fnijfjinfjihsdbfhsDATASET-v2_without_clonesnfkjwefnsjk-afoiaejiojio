//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 40
#define ALIVE 'O'   // Represents a living cell
#define DEAD '.'    // Represents a dead cell

void initializeBoard(char board[HEIGHT][WIDTH]);
void printBoard(char board[HEIGHT][WIDTH]);
void updateBoard(char board[HEIGHT][WIDTH]);
int countNeighbors(char board[HEIGHT][WIDTH], int x, int y);

int main() {
    char board[HEIGHT][WIDTH];
    initializeBoard(board);
    
    printf("===' FUTURISTIC GAME OF LIFE ==='\n");
    printf("Press CTRL+C to exit.\n");

    while (1) {
        printBoard(board);
        updateBoard(board);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}

void initializeBoard(char board[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) == 0 ? ALIVE : DEAD;
        }
    }
}

void printBoard(char board[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console for a futuristic effect
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(board[i][j]);
        }
        putchar('\n');
    }
    printf("=== Current Generation ===\n");
}

void updateBoard(char board[HEIGHT][WIDTH]) {
    char newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == ALIVE) {
                newBoard[i][j] = (neighbors < 2 || neighbors > 3) ? DEAD : ALIVE;
            } else {
                newBoard[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    memcpy(board, newBoard, sizeof(newBoard)); // Update the original board
}

int countNeighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue; // Skip the cell itself
            
            int newX = (x + i + HEIGHT) % HEIGHT; // Wrap around
            int newY = (y + j + WIDTH) % WIDTH;   // Wrap around
            
            if (board[newX][newY] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}