//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_ROWS 20
#define MAX_COLS 30

void print_board(char board[MAX_ROWS][MAX_COLS], int player_count, int player_num) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (board[i][j] == player_num + 1) {
                printf("X");
            } else if (board[i][j] == 0) {
                printf(".");
            } else {
                printf("%d", board[i][j]);
            }
        }
        printf("\n");
    }
}

void initialize_board(char board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    int player_count = rand() % (MAX_PLAYERS + 1);
    int board[MAX_ROWS][MAX_COLS];
    int player_num = 1;
    initialize_board(board);

    while (player_count > 0) {
        int x, y;
        printf("Player %d's turn\n", player_num);
        scanf("%d%d", &x, &y);
        if (board[x - 1][y - 1] == 0) {
            board[x - 1][y - 1] = player_num;
            player_count--;
        } else {
            printf("Invalid move\n");
        }
        print_board(board, player_count, player_num);
        if (player_count == 0) {
            printf("Game over\n");
            break;
        }
        player_num++;
    }

    return 0;
}