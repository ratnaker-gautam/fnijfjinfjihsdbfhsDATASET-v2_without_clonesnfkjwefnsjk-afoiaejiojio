//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_PAIRS 10

typedef struct {
    int value;
    int revealed;
} Tile;

void initializeBoard(Tile board[BOARD_SIZE][BOARD_SIZE]);
void revealTile(Tile board[BOARD_SIZE][BOARD_SIZE], int x, int y);
int checkWin(Tile board[BOARD_SIZE][BOARD_SIZE]);
int findEmptyTile(Tile board[BOARD_SIZE][BOARD_SIZE], int *x, int *y);
void shufflePairs(Tile board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    Tile board[BOARD_SIZE][BOARD_SIZE];
    int x, y;
    int gameOver = 0;

    initializeBoard(board);
    shufflePairs(board);

    printf("Welcome to Memory Game!\n");
    printf("Find all pairs to win!\n");

    while (!gameOver) {
        int x1, y1, x2, y2;
        revealTile(board, x1 = rand() % BOARD_SIZE, y1 = rand() % BOARD_SIZE);
        revealTile(board, x2 = rand() % BOARD_SIZE, y2 = rand() % BOARD_SIZE);

        if (board[x1][y1].value == board[x2][y2].value) {
            printf("You found a pair at (%d, %d) and (%d, %d)\n", x1, y1, x2, y2);

            if (checkWin(board)) {
                gameOver = 1;
                printf("Congratulations! You won!\n");
            }
        } else {
            printf("Try again! The tiles do not match.\n");
        }
    }

    return 0;
}

void initializeBoard(Tile board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].value = (i < BOARD_SIZE / 2) ? i * 2 + 1 : i * 2;
            board[i][j].revealed = 0;
        }
    }
}

void revealTile(Tile board[BOARD_SIZE][BOARD_SIZE], int x, int y) {
    if (board[x][y].revealed) return;

    board[x][y].revealed = 1;
}

int checkWin(Tile board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j, count = 0;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (!board[i][j].revealed) return 0;
            if (board[i][j].value == (i < BOARD_SIZE / 2) ? i * 2 + 1 : i * 2) count++;
        }
    }

    return count == NUM_PAIRS;
}

int findEmptyTile(Tile board[BOARD_SIZE][BOARD_SIZE], int *x, int *y) {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (!board[i][j].revealed) {
                *x = i;
                *y = j;
                return 1;
            }
        }
    }

    return 0;
}

void shufflePairs(Tile board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j, temp;
    int empty;
    Tile tempTile;

    srand(time(NULL));

    for (i = 0; i < NUM_PAIRS; i++) {
        findEmptyTile(board, &i, &j);

        empty = i;

        do {
            do {
                temp = rand() % BOARD_SIZE;
                tempTile = board[temp][rand() % BOARD_SIZE];
            } while (board[i][j].value != tempTile.value || board[i][j].revealed || board[temp][rand() % BOARD_SIZE].revealed);

            board[i][j] = tempTile;
            board[temp][rand() % BOARD_SIZE] = board[i][j];
        } while (empty != temp);
    }
}