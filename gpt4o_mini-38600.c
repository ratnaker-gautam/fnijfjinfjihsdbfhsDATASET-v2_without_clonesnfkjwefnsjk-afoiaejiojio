//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

char board[3][3];

void initializeBoard();
void printBoard();
int checkWin(char player);
int isBoardFull();
int minimax(int depth, int isMaximizing);
void aiMove();
void playerMove();

int main() {
    char choice;
    initializeBoard();

    while (1) {
        printBoard();

        // Check if the game has ended
        if (checkWin(PLAYER_X)) {
            printf("Player X wins!\n");
            break;
        }
        if (checkWin(PLAYER_O)) {
            printf("Player O wins!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a draw!\n");
            break;
        }

        // Player move
        playerMove();
        printBoard();

        // Check board status after player's move
        if (checkWin(PLAYER_X)) {
            printf("Player X wins!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a draw!\n");
            break;
        }

        // AI move
        aiMove();
    }

    return 0;
}

void initializeBoard() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = EMPTY;
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("-----------\n");
    }
    printf("\n");
}

int checkWin(char player) {
    // Check rows, columns and diagonals for a win
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return 1;
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return 1;

    return 0;
}

int isBoardFull() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY) return 0;
    return 1;
}

int minimax(int depth, int isMaximizing) {
    // Evaluate the current board state
    if (checkWin(PLAYER_O)) return 10 - depth;
    if (checkWin(PLAYER_X)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_O;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_X;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestScore = -1000;
    int moveX = -1, moveY = -1;
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_O;
                int score = minimax(0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    moveX = i;
                    moveY = j;
                }
            }
        }
    }

    if (moveX != -1 && moveY != -1) {
        board[moveX][moveY] = PLAYER_O;
    }
}

void playerMove() {
    int x, y;
    while (1) {
        printf("Enter your move (row and column) (0, 1 or 2): ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x <= 2 && y >= 0 && y <= 2 && board[x][y] == EMPTY) {
            board[x][y] = PLAYER_X;
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}