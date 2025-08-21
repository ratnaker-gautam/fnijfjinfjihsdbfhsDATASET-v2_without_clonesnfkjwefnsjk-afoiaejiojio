//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

char board[3][3];
int player;

void print_board() {
    int i, j;
    printf(" ");
    for (i = 0; i < 3; i++)
        printf(" %d", i + 1);
    printf("\n");
    for (i = 0; i < 3; i++) {
        printf("%d", i + 1);
        for (j = 0; j < 3; j++)
            printf(" %c", board[i][j]);
        printf("\n");
    }
}

int check_win() {
    int i, j;
    for (i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];
    return ' ';
}

int minimax(int depth, int is_maximizing) {
    int i, j;
    int best_score = is_maximizing ? -10000 : 10000;
    int score;
    if (depth == 0 || (score = check_win()) != ' ')
        return score;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = is_maximizing ? 'X' : 'O';
                score = minimax(depth - 1, !is_maximizing);
                board[i][j] = ' ';
                if (is_maximizing) {
                    best_score = fmax(score, best_score);
                } else {
                    best_score = fmin(score, best_score);
                }
            }
        }
    }
    return best_score;
}

void ai_move() {
    int i, j;
    int best_move = -1;
    int best_score = -10000;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'X';
                int score = minimax(2, 0);
                board[i][j] = ' ';
                if (score > best_score) {
                    best_score = score;
                    best_move = i * 3 + j;
                }
            }
        }
    }
    board[best_move / 3][best_move % 3] = 'X';
}

int main() {
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            board[i][j] = ' ';
    player = 1;
    print_board();
    while (check_win() == ' ') {
        if (player == 1) {
            int row, col;
            printf("Player 1's turn: ");
            scanf("%d %d", &row, &col);
            if (row < 1 || row > 3 || col < 1 || col > 3 || board[row - 1][col - 1] != ' ') {
                printf("Invalid move!\n");
                continue;
            }
            board[row - 1][col - 1] = 'O';
            player = 2;
        } else {
            ai_move();
            player = 1;
        }
        print_board();
    }
    int winner = check_win();
    if (winner == ' ')
        printf("Draw!\n");
    else
        printf("Player %d wins!\n", winner == 'X' ? 1 : 2);
    return 0;
}