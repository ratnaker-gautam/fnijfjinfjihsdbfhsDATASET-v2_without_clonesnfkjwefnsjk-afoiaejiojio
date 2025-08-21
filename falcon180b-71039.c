//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_MINES 10

typedef struct {
    int x;
    int y;
    char isMine;
} Cell;

void initBoard(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j].isMine = 0;
        }
    }
}

void placeMines(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    int count = 0;
    while (count < NUM_MINES) {
        int x = rand() % BOARD_SIZE;
        int y = rand() % BOARD_SIZE;
        if (!board[x][y].isMine) {
            board[x][y].isMine = 1;
            ++count;
        }
    }
}

void printBoard(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j].isMine) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Cell board[BOARD_SIZE][BOARD_SIZE];
    initBoard(board);
    placeMines(board);

    int playerX = 0;
    int playerY = 0;

    while (1) {
        system("clear");
        printBoard(board);

        char move;
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &move);

        switch (move) {
            case 'w':
                --playerY;
                break;
            case 'a':
                --playerX;
                break;
            case's':
                ++playerY;
                break;
            case 'd':
                ++playerX;
                break;
            default:
                printf("Invalid move\n");
                continue;
        }

        int x = playerX;
        int y = playerY;

        if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
            printf("Out of bounds\n");
            continue;
        }

        if (board[x][y].isMine) {
            printf("You hit a mine! Game over.\n");
            return 0;
        }

        playerX = x;
        playerY = y;
    }

    return 0;
}