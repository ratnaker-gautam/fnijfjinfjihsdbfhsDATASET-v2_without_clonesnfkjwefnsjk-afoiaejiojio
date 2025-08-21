//Falcon-180B DATASET v1.0 Category: Table Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void initBoard(char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '\0';
        }
    }
}

void printBoard(const char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(const char board[SIZE][SIZE]) {
    int i;

    // Check horizontal lines
    for (i = 0; i < SIZE; i++) {
        if (board[i][0]!= '\0' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // Check vertical lines
    for (i = 0; i < SIZE; i++) {
        if (board[0][i]!= '\0' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }

    // Check diagonal lines
    if (board[0][0]!= '\0' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if (board[0][2]!= '\0' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    initBoard(board);

    int player = 1;
    while (1) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y]!= '\0');

        board[x][y] = (player % 2 == 0)? 'X' : 'O';

        printBoard(board);

        if (checkWin(board)) {
            printf("Player %d wins!\n", player);
            break;
        }

        player++;
    }

    return 0;
}