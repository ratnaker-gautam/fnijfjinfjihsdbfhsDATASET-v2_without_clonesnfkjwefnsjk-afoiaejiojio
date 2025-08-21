//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X'; 
char ai = 'O';

void initializeBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void printBoard() {
    printf("  0 1 2\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("  -----\n");
    }
}

int checkWin(char mark) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark))
            return 1;
    }
    if ((board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
        (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark))
        return 1;
    return 0;
}

int availableMoves() {
    int count = 0;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ') count++;
    return count;
}

void playerMove() {
    int x, y;
    while (1) {
        printf("Enter your move (row and column) like '0 2': ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == ' ') {
            board[x][y] = player;
            break;
        } else {
            printf("Invalid move. The shadow of your intentions dims.\n");
        }
    }
}

int minimax(int depth, int isMaximizing) {
    if (checkWin(ai)) return 10 - depth;
    if (checkWin(player)) return depth - 10;
    if (availableMoves() == 0) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = ai;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = ' ';
                    if (score > bestScore) bestScore = score;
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
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestScore = -1000;
    int move[2] = {-1, -1};
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = ai;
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
        board[move[0]][move[1]] = ai;
    }
}

void playGame() {
    initializeBoard();
    while (availableMoves() > 0) {
        printBoard();
        playerMove();
        if (checkWin(player)) {
            printBoard();
            printf("The cosmos reminds you, you have won!\n");
            return;
        }
        if (availableMoves() == 0) break;

        aiMove();
        if (checkWin(ai)) {
            printBoard();
            printf("The inescapable void deepens, you have lost.\n");
            return;
        }
    }
    printBoard();
    printf("Ah, a game played without victors or losers; the eternal draw.\n");
}

int main() {
    printf("Welcome to the surrealist Tic Tac Toe!\n");
    playGame();
    return 0;
}