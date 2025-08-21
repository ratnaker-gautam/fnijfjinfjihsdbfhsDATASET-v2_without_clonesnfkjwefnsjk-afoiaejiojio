//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 30
#define WIDTH 80
#define BOARD_SIZE (HEIGHT * WIDTH)

typedef struct {
    int x, y;
} Point;

void createBoard(int board[BOARD_SIZE]) {
    int i;
    for (i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void printBoard(int board[BOARD_SIZE]) {
    int i;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == 0) {
            printf("  ");
        } else {
            printf("* ");
        }
        if ((i + 1) % WIDTH == 0) {
            printf("\n");
        }
    }
}

void nextGeneration(int board[BOARD_SIZE]) {
    int i, j, neighbors;
    int newBoard[BOARD_SIZE];

    for (i = 0; i < BOARD_SIZE; i++) {
        neighbors = 0;
        if (i > 0 && board[i - 1] == 1) {
            neighbors++;
        }
        if (i < HEIGHT - 1 && board[i + 1] == 1) {
            neighbors++;
        }
        if (i > 0 && i < HEIGHT - 1 && board[i - 1] == 1 && board[i + 1] == 1) {
            neighbors++;
        }
        if (i > 0 && board[i - 1] == 1 && board[i] == 1) {
            neighbors++;
        }
        if (i < HEIGHT - 1 && board[i + 1] == 1 && board[i] == 1) {
            neighbors++;
        }
        if (neighbors == 3 || (neighbors == 2 && board[i] == 1)) {
            newBoard[i] = 1;
        } else {
            newBoard[i] = 0;
        }
    }

    for (i = 0; i < BOARD_SIZE; i++) {
        board[i] = newBoard[i];
    }
}

int main() {
    srand(time(0));
    int board[BOARD_SIZE];

    createBoard(board);
    printBoard(board);

    int generation = 0;
    while (1) {
        nextGeneration(board);
        printBoard(board);
        generation++;
        if (generation == 500) {
            break;
        }
    }

    return 0;
}