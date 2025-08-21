//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

// Function prototypes
void initializeBoard(int board[HEIGHT][WIDTH]);
void printBoard(int board[HEIGHT][WIDTH]);
void updateBoard(int board[HEIGHT][WIDTH]);
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y);
void userSetup(int board[HEIGHT][WIDTH]);

int main() {
    // The main function that organizes the game flow
    int board[HEIGHT][WIDTH];

    // Initialize our game board
    initializeBoard(board);
    
    // Allow the user to set up the board
    userSetup(board);
    
    // Game loop: continuously update the board and print
    while (1) {
        printBoard(board);
        updateBoard(board);
        usleep(200000); // Pause for a while before the next update
    }

    return 0;
}

void initializeBoard(int board[HEIGHT][WIDTH]) {
    // Here, we initialize the board to a dead state (0s).
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[HEIGHT][WIDTH]) {
    // Let's take a moment to print the current state of our board.
    system("clear"); // Clear the terminal for fresh display
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(board[i][j] ? "██" : "  "); // Display alive cells
        }
        printf("\n");
    }
}

void updateBoard(int board[HEIGHT][WIDTH]) {
    // We need to create a new board to store the next generation.
    int newBoard[HEIGHT][WIDTH];
    memset(newBoard, 0, sizeof(newBoard)); // Clear new board

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countNeighbors(board, i, j);

            // Applying the Game of Life rules
            if (board[i][j] == 1) {
                newBoard[i][j] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
            } else {
                newBoard[i][j] = (aliveNeighbors == 3) ? 1 : 0;
            }
        }
    }

    // Now we replace the old board with the new board
    memcpy(board, newBoard, sizeof(newBoard));
}

int countNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    // Let's count the alive neighbors around a cell
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int ni = x + dx, nj = y + dy;

            // Check for bounds
            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                count += board[ni][nj];
            }
        }
    }
    return count;
}

void userSetup(int board[HEIGHT][WIDTH]) {
    // Allow the user to set up the initial configuration of cells
    printf("Set up your initial configuration (Press ENTER to stop):\n");
    char input[WIDTH + 2]; // Extra space for newline and null terminator

    while (1) {
        printf("Enter row pattern (xxxxxx for alive, whitespace for dead): ");
        fgets(input, sizeof(input), stdin);

        if (input[0] == '\n') break; // Break on empty input

        // Fill the board based on user input
        for (int j = 0; j < WIDTH && input[j] != '\n'; j++) {
            board[0][j] = (input[j] == 'x') ? 1 : 0; // Treat 'x' as alive
        }

        // Shift existing rows down
        for (int i = HEIGHT - 1; i > 0; i--) {
            memcpy(board[i], board[i - 1], sizeof(int) * WIDTH);
        }
    }
}