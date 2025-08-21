//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

void init() {
    srand(time(NULL));
}

void draw(int board[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int board[10][10], int x, int y, int player) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + 10) % 10][(y + j + 10) % 10] == player) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    init();

    int board[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            board[i][j] = 0;
        }
    }

    Point player1 = {3, 3};
    Point player2 = {6, 3};

    board[player1.x][player1.y] = 1;
    board[player2.x][player2.y] = 2;

    while (1) {
        draw(board);
        printf("Player 1's turn.\n");
        int x1, y1;
        scanf("%d %d", &x1, &y1);
        if (board[x1][y1]!= 0) {
            printf("Invalid move.\n");
            continue;
        }
        board[x1][y1] = 1;
        int neighbors1 = countNeighbors(board, x1, y1, 1);
        if (neighbors1 == 3) {
            board[player1.x][player1.y] = 0;
            board[player2.x][player2.y] = 0;
            printf("Player 1 wins!\n");
            break;
        }
    }

    return 0;
}