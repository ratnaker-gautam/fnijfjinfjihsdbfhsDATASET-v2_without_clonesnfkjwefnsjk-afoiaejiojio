//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

char board[3][3] = {
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
};

void displayBoard() {
    printf("  1   2   3\n");
    for (int i = 0; i < 3; i++) {
        printf("%d", i + 1);
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf(" -----------\n");
    }
    printf("\n");
}

int checkWinner(char player) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1;
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }
    return 0;
}

int isBoardFull() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void playerMove() {
    int row, col;
    while (1) {
        printf("Art thou ready to make thy move? Enter row and column (1-3): ");
        scanf("%d %d", &row, &col);
        if (row >= 1 && row <= 3 && col >= 1 && col <= 3 && board[row - 1][col - 1] == EMPTY) {
            board[row - 1][col - 1] = PLAYER;
            break;
        } else {
            printf("Alas! That space is taken or out of bounds. Try again.\n");
        }
    }
}

void aiMove() {
    int bestScore = -100;
    int moveRow = -1, moveCol = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    board[moveRow][moveCol] = AI;
    printf("The wise AI hath made its move at (%d, %d).\n", moveRow + 1, moveCol + 1);
}

int minimax(int depth, int isMaximizing) {
    if (checkWinner(AI)) return 10 - depth;
    if (checkWinner(PLAYER)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -100;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    bestScore = (score > bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 100;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    bestScore = (score < bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int main() {
    printf("Welcome to the Royal Game of Tic Tac Toe! Prepare thyself!\n");
    while (1) {
        displayBoard();
        playerMove();
        if (checkWinner(PLAYER)) {
            displayBoard();
            printf("Thou art the champion! Huzzah!\n");
            break;
        }
        if (isBoardFull()) {
            displayBoard();
            printf("The match ends in a stalemate... Alas!\n");
            break;
        }
        aiMove();
        if (checkWinner(AI)) {
            displayBoard();
            printf("The AI hath triumphed! Better luck next time!\n");
            break;
        }
        if (isBoardFull()) {
            displayBoard();
            printf("The match ends in a stalemate... Alas!\n");
            break;
        }
    }
    return 0;
}