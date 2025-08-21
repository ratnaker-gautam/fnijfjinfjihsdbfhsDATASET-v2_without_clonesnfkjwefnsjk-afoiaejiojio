//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initializeBoard(int board[HEIGHT][WIDTH]);
void displayBoard(int board[HEIGHT][WIDTH]);
void updateBoard(int board[HEIGHT][WIDTH]);
int getLiveNeighbors(int board[HEIGHT][WIDTH], int x, int y);

int main() {
    int board[HEIGHT][WIDTH];
    char choice;

    printf("Welcome to Conway's Game of Life!\n");
    printf("Let's start by initializing the board with some live cells.\n");
    
    initializeBoard(board);
    
    do {
        displayBoard(board);
        updateBoard(board);
        printf("Press 'c' to continue to the next generation, or 'q' to quit: ");
        scanf(" %c", &choice);
        
        if (choice != 'q') {
            printf("\nAdvancing to the next generation...\n");
            sleep(1); // Pause for 1 second before showing next generation
        }
    } while (choice != 'q');

    printf("Thank you for playing!\n");
    return 0;
}

void initializeBoard(int board[HEIGHT][WIDTH]) {
    // Fill the board with dead cells
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
    
    // A simple glider pattern
    board[1][2] = 1;
    board[2][3] = 1;
    board[3][1] = 1;
    board[3][2] = 1;
    board[3][3] = 1;
}

void displayBoard(int board[HEIGHT][WIDTH]) {
    printf("\nCurrent State:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("O ");  // Live cell
            } else {
                printf(". ");  // Dead cell
            }
        }
        printf("\n");
    }
}

void updateBoard(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];

    // Apply the rules of the Game of Life to update the board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int liveNeighbors = getLiveNeighbors(board, i, j);
            
            if (board[i][j] == 1) {
                // Any live cell with fewer than two live neighbors dies
                // Any live cell with two or three live neighbors lives
                // Any live cell with more than three live neighbors dies
                newBoard[i][j] = (liveNeighbors == 2 || liveNeighbors == 3) ? 1 : 0;
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell
                newBoard[i][j] = (liveNeighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy new board back to original board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int getLiveNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            
            int newX = x + i;
            int newY = y + j;
            
            // Check bounds and count live neighbors
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                count += board[newX][newY];
            }
        }
    }

    return count;
}