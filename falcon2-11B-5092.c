//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: protected
#include <stdio.h>

int main() {
    int board[3][3] = {0};
    int player = 1;
    int space;

    printf("Welcome to Tic Tac Toe!\n");
    printf("Please enter your move (0-8): ");
    scanf("%d", &space);

    if (space < 0 || space > 8) {
        printf("Invalid move. Please try again.\n");
        return 1;
    }

    board[space / 3][space % 3] = player;
    if (space == 0)
        player = 2;

    printf("Player %d has played at %d\n", player, space);

    if (checkWin(board, player)) {
        printf("Player %d has won!\n", player);
        return 0;
    }

    if (checkDraw(board)) {
        printf("It's a draw!\n");
        return 0;
    }

    printf("Player %d's turn\n", player);
    player = 3 - player;
    return 0;
}

int checkWin(int board[3][3], int player) {
    int i, j;

    for (i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }

    for (j = 0; j < 3; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player)
            return 1;
        if (board[j][0] == player && board[j][1] == player && board[j][2] == player)
            return 1;
    }

    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;
    if (board[2][0] == player && board[1][1] == player && board[0][2] == player)
        return 1;

    return 0;
}

int checkDraw(int board[3][3]) {
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == 0)
                return 0;
        }
    }

    return 1;
}