//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: synchronous
#include <stdio.h>
#include <string.h>

#define BOARD_SIZE 8

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
            if (j < BOARD_SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < BOARD_SIZE - 1) {
            for (j = 0; j < BOARD_SIZE; j++) {
                printf(i % 2 == 0 ? "---" : "   ");
                if (j < BOARD_SIZE - 1)
                    printf("-");
            }
            printf("\n");
        }
    }
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    int i, j, x, y;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    x = y = 0;

    while (x < BOARD_SIZE && y < BOARD_SIZE) {
        board[x][y] = 'X';

        if (x < BOARD_SIZE - 2 && board[x + 1][y] == ' ') {
            x++;
            continue;
        }

        if (y < BOARD_SIZE - 2 && board[x][y + 1] == ' ') {
            y++;
            continue;
        }

        if (x > 0 && board[x - 1][y] == ' ') {
            x--;
            continue;
        }

        if (y > 0 && board[x][y - 1] == ' ') {
            y--;
            continue;
        }

        if (x < BOARD_SIZE - 2 && board[x + 1][y] == ' ') {
            x++;
            continue;
        }

        if (y < BOARD_SIZE - 2 && board[x][y + 1] == ' ') {
            y++;
            continue;
        }

        if (x > 0 && y > 0 && board[x - 1][y - 1] == ' ') {
            x--;
            y--;
            continue;
        }

        if (x > 0 && y < BOARD_SIZE - 1 && board[x - 1][y + 1] == ' ') {
            x--;
            y++;
            continue;
        }

        printf("Impossible situation! X's cannot be placed.\n");
        break;
    }

    print_board(board);

    return 0;
}