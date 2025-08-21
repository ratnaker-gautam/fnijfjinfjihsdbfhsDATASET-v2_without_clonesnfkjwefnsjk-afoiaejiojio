//Falcon-180B DATASET v1.0 Category: Table Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

void initBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(0));
    char board[3][3] = { { '-', '-', '-' }, { '-', '-', '-' }, { '-', '-', '-' } };
    initBoard(board);
    int turn = 0;
    while (1) {
        system("clear");
        printBoard(board);
        printf("Player %d's turn\n", turn + 1);
        Point p;
        if (turn % 2 == 0) {
            p.x = 0;
            p.y = 0;
        } else {
            p.x = 2;
            p.y = 2;
        }
        board[p.x][p.y] = 'X';
        if (checkWin(board)) {
            printf("Player %d wins!\n", turn + 1);
            break;
        }
        turn++;
        if (turn == 9) {
            printf("It's a draw.\n");
            break;
        }
    }
    return 0;
}