//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define ROWS 20
#define COLS 40

// Function Prototypes
void initializeBoard(int board[ROWS][COLS]);
void displayBoard(int board[ROWS][COLS]);
void updateBoard(int board[ROWS][COLS], int newBoard[ROWS][COLS]);
int countNeighbors(int board[ROWS][COLS], int x, int y);
void clearScreen();

int main() {
    int board[ROWS][COLS];
    int newBoard[ROWS][COLS];
    
    initializeBoard(board);

    while (1) {
        clearScreen();
        displayBoard(board);
        updateBoard(board, newBoard);
        memcpy(board, newBoard, sizeof(board));
        usleep(200000); // Delay for 200ms for better visualization
    }

    return 0;
}

// Function to initialize the board with some live cells
void initializeBoard(int board[ROWS][COLS]) {
    memset(board, 0, sizeof(int) * ROWS * COLS); // Clear the board

    // Create a glider pattern
    board[1][2] = 1;
    board[2][3] = 1;
    board[3][1] = 1;
    board[3][2] = 1;
    board[3][3] = 1;

    // You can uncomment the below for a pulsar pattern
    /*
    board[5][2] = board[5][3] = board[5][4] = board[5][5] = 1;
    board[6][0] = board[6][1] = board[6][4] = board[6][5] = board[6][6] = board[6][7] = 1;
    board[7][0] = board[7][1] = board[7][4] = board[7][5] = board[7][6] = board[7][7] = 1;
    board[8][2] = board[8][3] = board[8][4] = board[8][5] = 1;
    */
}

// Function to display the board
void displayBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1)
                printf("o");
            else
                printf(" ");
        }
        printf("\n");
    }
    printf("\nPress Ctrl+C to exit.\n");
}

// Function to update the board based on the Game of Life rules
void updateBoard(int board[ROWS][COLS], int newBoard[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == 1) {
                // Any live cell with two or three live neighbours survives
                newBoard[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                // Any dead cell with exactly three live neighbours becomes a live cell
                newBoard[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
}

// Function to count live neighbors around a given cell
int countNeighbors(int board[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int newX = x + dx;
            int newY = y + dy;
            if (newX >= 0 && newX < ROWS && newY >= 0 && newY < COLS) {
                count += board[newX][newY];
            }
        }
    }
    return count;
}

// Function to clear the terminal screen
void clearScreen() {
#ifdef __linux__
    printf("\033[H\033[J");
#else
    system("clear");
#endif
}