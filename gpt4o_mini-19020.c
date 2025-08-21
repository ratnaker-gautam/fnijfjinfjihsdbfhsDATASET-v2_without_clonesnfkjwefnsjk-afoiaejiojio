//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void printBoard(char board[3][3]);
int checkWinner(char board[3][3]);
void playerMove(char board[3][3]);
void aiMove(char board[3][3]);
int minimax(char board[3][3], int depth, int isMaximizing);
int isMovesLeft(char board[3][3]);
void copyBoard(char src[3][3], char dest[3][3]);

int main() {
    char board[3][3] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };
    
    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);
    
    while (1) {
        playerMove(board);
        printBoard(board);
        
        if (checkWinner(board)) {
            printf("You win!\n");
            break;
        }
        
        if (!isMovesLeft(board)) {
            printf("It's a draw!\n");
            break;
        }
        
        aiMove(board);
        printBoard(board);
        
        if (checkWinner(board)) {
            printf("AI wins!\n");
            break;
        }
        
        if (!isMovesLeft(board)) {
            printf("It's a draw!\n");
            break;
        }
    }
    
    return 0;
}

void printBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int checkWinner(char board[3][3]) {
    for (int row = 0; row < 3; row++)
        if (board[row][0] == board[row][1] && board[row][1] == board[row][2] && board[row][0] != EMPTY)
            return 1;

    for (int col = 0; col < 3; col++)
        if (board[0][col] == board[1][col] && board[1][col] == board[2][col] && board[0][col] != EMPTY)
            return 1;

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return 1;

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return 1;

    return 0;
}

void playerMove(char board[3][3]) {
    int x, y;
    
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        
        if (x < 0 || x > 2 || y < 0 || y > 2 || board[x][y] != EMPTY) {
            printf("Invalid move, try again.\n");
        } else {
            board[x][y] = PLAYER;
            break;
        }
    }
}

void aiMove(char board[3][3]) {
    int bestValue = -1000;
    int bestMove[2] = {-1, -1};
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveValue = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                
                if (moveValue > bestValue) {
                    bestMove[0] = i;
                    bestMove[1] = j;
                    bestValue = moveValue;
                }
            }
        }
    }
    
    board[bestMove[0]][bestMove[1]] = AI;
}

int minimax(char board[3][3], int depth, int isMaximizing) {
    int score = checkWinner(board);
    if (score) return isMaximizing ? -1 : 1;
    if (!isMovesLeft(board)) return 0;

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = fmax(best, minimax(board, depth + 1, 0));
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best = fmin(best, minimax(board, depth + 1, 1));
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

int isMovesLeft(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                return 1;
    return 0;
}