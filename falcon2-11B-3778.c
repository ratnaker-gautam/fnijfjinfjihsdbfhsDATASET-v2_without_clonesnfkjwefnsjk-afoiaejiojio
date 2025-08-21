//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void draw_board(int board[][7]) {
    int i, j;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            printf(" %d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int board[7][7];
    srand(time(NULL));

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            board[i][j] = rand() % 2 + 1;
        }
    }

    draw_board(board);
    printf("\n");

    for (int turn = 0; turn < 7; turn++) {
        int i, j;
        int moves = 0;

        for (i = 0; i < 7; i++) {
            for (j = 0; j < 7; j++) {
                if (board[i][j] == 0) {
                    board[i][j] = turn;
                    moves++;
                    break;
                }
            }
            if (moves > 0) {
                break;
            }
        }

        if (moves == 0) {
            printf("Draw!\n");
            break;
        }

        draw_board(board);
        printf("\n");
    }

    return 0;
}