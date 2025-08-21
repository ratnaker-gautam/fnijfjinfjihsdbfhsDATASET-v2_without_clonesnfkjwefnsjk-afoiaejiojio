//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 6
#define MAX_MOVES 2

typedef struct Checker {
    int x, y;
    char color;
} Checker;

Checker board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].x = -1;
            board[i][j].y = -1;
            board[i][j].color = '\0';
        }
    }
}

void placeChecker(Checker checker) {
    board[checker.x][checker.y] = checker;
}

int moveChecker(Checker checker, int dx, int dy) {
    if (dx < 0 || dx >= BOARD_SIZE || dy < 0 || dy >= BOARD_SIZE) {
        return -1;
    }

    if (board[dx][dy].x != -1) {
        return -1;
    }

    checker.x += dx;
    checker.y += dy;

    return 0;
}

int main() {
    initializeBoard();

    Checker checker1 = { 0, 0, 'a' };
    placeChecker(checker1);

    Checker checker2 = { 5, 5, 'b' };
    placeChecker(checker2);

    int move = moveChecker(checker1, 1, 0);

    if (move == 0) {
        printf("Checker moved successfully.\n");
    } else {
        printf("Move invalid.\n");
    }

    return 0;
}