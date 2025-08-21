//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: intelligent
#include <stdio.h>
#include <stdbool.h>

#define MAX_MOVES 64

bool isGameOver(int board[8][8]) {
    for (int i = 0; i < 8; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return true;
    }

    for (int i = 0; i < 8; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return true;
    }

    return false;
}

bool isStaleMate(int board[8][8]) {
    int whiteKingIndex = -1, blackKingIndex = -1;

    for (int i = 0; i < 8; i++) {
        if (board[i][7] == 'W') {
            whiteKingIndex = i;
            break;
        }
    }

    for (int i = 0; i < 8; i++) {
        if (board[7][i] == 'B') {
            blackKingIndex = i;
            break;
        }
    }

    for (int i = 0; i < 8; i++) {
        if (board[i][i] == 'B') {
            return true;
        }
    }

    for (int i = 0; i < 8; i++) {
        if (board[i][i] == 'W') {
            return true;
        }
    }

    return false;
}

int evaluatePosition(int board[8][8]) {
    int score = 0;

    for (int i = 0; i < 8; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            score += 10;
        if (board[i][7] == board[i][6] && board[i][6] == board[i][5])
            score -= 10;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            score += 10;
        if (board[7][i] == board[6][i] && board[6][i] == board[5][i])
            score -= 10;

        if (board[i][i] == 'B')
            score += 100;
        if (board[i][i] == 'W')
            score -= 100;
    }

    return score;
}

void printBoard(int board[8][8]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void getNextMove(int board[8][8], int depth, int player, int move) {
    if (depth == 0 || isGameOver(board) || isStaleMate(board)) {
        printf("Best move: %d\n", move);
        return;
    }

    if (player == 0) {
        player = 1;
    } else {
        player = 0;
    }

    int bestMove = -1;
    int bestScore = -100000;

    for (int i = 0; i < MAX_MOVES; i++) {
        if (board[i / 8][i % 8]!= '.')
            continue;

        int newBoard[8][8] = {0};
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                newBoard[j][k] = board[j][k];
            }
        }

        newBoard[i / 8][i % 8] = 'W';
        if (player == 0) {
            int score = evaluatePosition(newBoard) + depth * 10;
            if (score > bestScore) {
                bestMove = i;
                bestScore = score;
            }
        } else {
            int score = evaluatePosition(newBoard) - depth * 10;
            if (score < bestScore) {
                bestMove = i;
                bestScore = score;
            }
        }
    }

    printBoard(board);
    printf("Best move: %d\n", bestMove);
}

int main() {
    int board[8][8] = {0};

    board[0][0] = 'P';
    board[0][1] = 'P';
    board[0][2] = 'R';
    board[0][3] = 'N';
    board[0][4] = 'B';
    board[0][5] = 'Q';
    board[0][6] = 'K';
    board[0][7] = 'B';

    board[1][0] = 'P';
    board[1][1] = 'P';
    board[1][2] = 'R';
    board[1][3] = 'N';
    board[1][4] = 'B';
    board[1][5] = 'Q';
    board[1][6] = 'K';
    board[1][7] = 'B';

    board[2][0] = 'p';
    board[2][1] = 'p';
    board[2][2] = 'r';
    board[2][3] = 'n';
    board[2][4] = 'b';
    board[2][5] = 'q';
    board[2][6] = 'k';
    board[2][7] = 'b';

    board[3][0] = 'P';
    board[3][1] = 'P';
    board[3][2] = 'R';
    board[3][3] = 'N';
    board[3][4] = 'B';
    board[3][5] = 'Q';
    board[3][6] = 'K';
    board[3][7] = 'B';

    board[4][0] = 'P';
    board[4][1] = 'P';
    board[4][2] = 'R';
    board[4][3] = 'N';
    board[4][4] = 'B';
    board[4][5] = 'Q';
    board[4][6] = 'K';
    board[4][7] = 'B';

    board[5][0] = 'P';
    board[5][1] = 'P';
    board[5][2] = 'R';
    board[5][3] = 'N';
    board[5][4] = 'B';
    board[5][5] = 'Q';
    board[5][6] = 'K';
    board[5][7] = 'B';

    board[6][0] = 'P';
    board[6][1] = 'P';
    board[6][2] = 'R';
    board[6][3] = 'N';
    board[6][4] = 'B';
    board[6][5] = 'Q';
    board[6][6] = 'K';
    board[6][7] = 'B';

    board[7][0] = 'P';
    board[7][1] = 'P';
    board[7][2] = 'R';
    board[7][3] = 'N';
    board[7][4] = 'B';
    board[7][5] = 'Q';
    board[7][6] = 'K';
    board[7][7] = 'B';

    getNextMove(board, 0, 0, -1);

    return 0;
}