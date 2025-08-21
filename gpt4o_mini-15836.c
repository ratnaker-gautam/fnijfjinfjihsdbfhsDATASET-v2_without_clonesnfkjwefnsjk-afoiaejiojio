//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '
#define SIZE 3

char board[SIZE][SIZE];
char currentPlayer;
int movesCount = 0;

void initializeBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

void displayBoard() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int isWinner(char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;

        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }
    
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1;

    return 0;
}

int isBoardFull() {
    return movesCount == SIZE * SIZE;
}

void playerMove() {
    int row, col;
    do {
        printf("Enter row (0-2) and column (0-2) for %c: ", currentPlayer);
        scanf("%d %d", &row, &col);
    } while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY);
    
    board[row][col] = currentPlayer;
    movesCount++;
}

int minimax(int depth, int isMaximizing) {
    char opponent = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;

    if (isWinner(PLAYER_X))
        return -10 + depth;
    if (isWinner(PLAYER_O))
        return 10 - depth;
    if (isBoardFull())
        return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_O;
                    movesCount++;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY; // Undo move
                    movesCount--;
                    bestScore = (score > bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_X;
                    movesCount++;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY; // Undo move
                    movesCount--;
                    bestScore = (score < bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestValue = -1000, bestMoveRow = -1, bestMoveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_O;
                movesCount++;
                int moveValue = minimax(0, 0);
                board[i][j] = EMPTY; // Undo move
                movesCount--;
                
                if (moveValue > bestValue) {
                    bestMoveRow = i;
                    bestMoveCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }

    if (bestMoveRow != -1 && bestMoveCol != -1) {
        board[bestMoveRow][bestMoveCol] = PLAYER_O;
        movesCount++;
        printf("AI (O) has chosen: Row %d, Column %d\n", bestMoveRow, bestMoveCol);
    }
}

int main() {
    printf("Welcome to Tic Tac Toe!\n");
    printf("You are player X and the AI is player O.\n");
    
    initializeBoard();
    currentPlayer = PLAYER_X;

    while (1) {
        displayBoard();
        printf("Current turn: %c\n", currentPlayer);

        if (currentPlayer == PLAYER_X) {
            playerMove();
        } else {
            aiMove();
        }

        if (isWinner(currentPlayer)) {
            displayBoard();
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

        if (isBoardFull()) {
            displayBoard();
            printf("It's a draw!\n");
            break;
        }

        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    return 0;
}