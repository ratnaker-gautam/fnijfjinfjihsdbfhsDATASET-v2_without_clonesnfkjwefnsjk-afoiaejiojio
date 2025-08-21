//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROWS 20
#define MAX_COLS 20

void initializeBoard(int board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[MAX_ROWS][MAX_COLS]) {
    system("clear");
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (board[i][j] == 1)
                printf("◼");
            else
                printf("◻");
        }
        printf("\n");
    }
}

int countNeighbors(int board[MAX_ROWS][MAX_COLS], int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int newRow = (row + i + MAX_ROWS) % MAX_ROWS;
            int newCol = (col + j + MAX_COLS) % MAX_COLS;
            count += board[newRow][newCol];
        }
    }
    return count;
}

void updateBoard(int board[MAX_ROWS][MAX_COLS]) {
    int newBoard[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == 1) {
                newBoard[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                newBoard[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
    memcpy(board, newBoard, sizeof(newBoard));
}

int main() {
    int board[MAX_ROWS][MAX_COLS];
    int generations;

    initializeBoard(board);
    printf("Welcome to Conway's Game of Life!\n");
    printf("Enter initial configuration (y for alive, n for dead, row col):\n");

    char command[10];
    while (1) {
        printf("Enter your command (e.g., y 2 3 to set alive, q to quit): ");
        fgets(command, sizeof(command), stdin);
        if (strncmp(command, "q", 1) == 0) {
            break;
        }
        char state;
        int row, col;
        if (sscanf(command, " %c %d %d", &state, &row, &col) == 3) {
            if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS) {
                board[row][col] = (state == 'y' || state == 'Y') ? 1 : 0;
            } else {
                printf("Invalid row or column. Please try again.\n");
            }
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }

    printf("Enter the number of generations to simulate: ");
    scanf("%d", &generations);
    printf("Starting simulation...\n");

    for (int i = 0; i < generations; i++) {
        printBoard(board);
        updateBoard(board);
        usleep(500000); // sleep for half a second
    }

    printf("Simulation complete. Goodbye!\n");
    return 0;
}