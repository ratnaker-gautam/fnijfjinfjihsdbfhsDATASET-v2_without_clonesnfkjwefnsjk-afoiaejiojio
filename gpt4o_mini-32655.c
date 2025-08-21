//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define LIVE '#'
#define DEAD '.'

void initializeBoard(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = DEAD;
        }
    }
}

void displayBoard(char board[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + i;
            int newY = y + j;
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                if (board[newX][newY] == LIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void updateBoard(char board[HEIGHT][WIDTH]) {
    char newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == LIVE) {
                newBoard[i][j] = (neighbors == 2 || neighbors == 3) ? LIVE : DEAD;
            } else {
                newBoard[i][j] = (neighbors == 3) ? LIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

void seedBoard(char board[HEIGHT][WIDTH]) {
    // Manual seed - user can change this if they want a different pattern
    board[4][4] = LIVE;
    board[4][5] = LIVE;
    board[4][6] = LIVE;
    board[5][5] = LIVE; // A simple block pattern
}

int main() {
    char board[HEIGHT][WIDTH];
    initializeBoard(board);
    seedBoard(board);

    int generations;

    printf("Enter number of generations: ");
    scanf("%d", &generations);

    for (int i = 0; i < generations; i++) {
        displayBoard(board);
        updateBoard(board);
        usleep(300000); // Sleep for 300 milliseconds to visualize progression
    }

    printf("Game Over\n");
    return 0;
}