//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Dennis Ritchie
#include <stdio.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char computer = 'O';

void initializeBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < SIZE - 1)
            printf("---|---|---\n");
    }
    printf("\n");
}

int checkWin(char mark) {
    for (int i = 0; i < SIZE; i++)
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark))
            return 1;

    if ((board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
        (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark))
        return 1;

    return 0;
}

int isBoardFull() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}

void playerMove() {
    int x, y;
    while (1) {
        printf("Enter your move (row and column) [0-2] (e.g., 1 1): ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == ' ') {
            board[x][y] = player;
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

int minimax(int depth, int isMaximizing) {
    if (checkWin(computer))
        return 1;
    if (checkWin(player))
        return -1;
    if (isBoardFull())
        return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = computer;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = ' ';
                    if (score > bestScore)
                        bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = ' ';
                    if (score < bestScore)
                        bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void computerMove() {
    int bestScore = -1000;
    int move[2] = {-1, -1};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = computer;
                int score = minimax(0, 0);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    move[0] = i;
                    move[1] = j;
                }
            }
        }
    }
    if (move[0] != -1) {
        board[move[0]][move[1]] = computer;
    }
}

int main() {
    initializeBoard();
    printBoard();
    while (1) {
        playerMove();
        printBoard();
        if (checkWin(player)) {
            printf("Congratulations! You win!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a draw!\n");
            break;
        }
        computerMove();
        printBoard();
        if (checkWin(computer)) {
            printf("Computer wins! Better luck next time.\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a draw!\n");
            break;
        }
    }
    return 0;
}