//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROWS 20
#define COLS 40

void initializeBoard(int board[ROWS][COLS]);
void printBoard(int board[ROWS][COLS]);
void updateBoard(int board[ROWS][COLS]);
int countLiveNeighbors(int board[ROWS][COLS], int x, int y);
void clearScreen();

int main() {
    int board[ROWS][COLS];
    char command;

    // Initialize the random seed for random starting configuration
    srand(time(NULL));
    initializeBoard(board);

    printf("Welcome to Conway's Game of Life! 🎉\n");
    printf("Press 's' to start the simulation, 'q' to quit at any time.\n");

    while (1) {
        printBoard(board);
        printf("Enter command: ");
        scanf(" %c", &command);

        if (command == 's') {
            while (1) {
                updateBoard(board);
                printBoard(board);
                usleep(200000); // sleep for 200 milliseconds

                // Check for user command to quit
                printf("Press 'q' to quit, any other key to continue...\n");
                char c = getchar();
                if (c == 'q') {
                    printf("Exiting the simulation. Goodbye! 👋\n");
                    return 0;
                }
            }
        } else if (command == 'q') {
            printf("Exiting the simulation. Goodbye! 👋\n");
            break;
        } else {
            printf("Invalid command! Please enter 's' to start or 'q' to quit.\n");
        }
    }

    return 0;
}

void initializeBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2; // Randomly fill the board with 0s and 1s
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    clearScreen();
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("█ "); // Alive cell
            } else {
                printf("  "); // Dead cell
            }
        }
        printf("\n");
    }
}

void updateBoard(int board[ROWS][COLS]) {
    int newBoard[ROWS][COLS] = {0};

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int liveNeighbors = countLiveNeighbors(board, i, j);

            // Apply the Game of Life rules
            if (board[i][j] == 1) {
                newBoard[i][j] = (liveNeighbors == 2 || liveNeighbors == 3) ? 1 : 0;
            } else {
                newBoard[i][j] = (liveNeighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy the new state into the original board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int countLiveNeighbors(int board[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Avoid counting the cell itself
            if (i == 0 && j == 0) continue;

            int newX = x + i;
            int newY = y + j;

            if (newX >= 0 && newX < ROWS && newY >= 0 && newY < COLS) {
                count += board[newX][newY];
            }
        }
    }
    return count;
}

void clearScreen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}