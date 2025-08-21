//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int isWinner(char board[SIZE][SIZE], char mark);
int isFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int bestMove(char board[SIZE][SIZE]);
void playGame();

int main() {
    printf("Welcome to the Ultimate Tic Tac Toe!\n");
    printf("You are 'X' and the AI is 'O'. Let's begin!\n");
    playGame();
    return 0;
}

void playGame() {
    char board[SIZE][SIZE];
    initializeBoard(board);

    while (1) {
        displayBoard(board);
        playerMove(board);
        
        if (isWinner(board, 'X')) {
            displayBoard(board);
            printf("Congratulations! You win!\n");
            break;
        }
        
        if (isFull(board)) {
            displayBoard(board);
            printf("It's a draw!\n");
            break;
        }
        
        aiMove(board);
        
        if (isWinner(board, 'O')) {
            displayBoard(board);
            printf("AI wins! Better luck next time!\n");
            break;
        }
        
        if (isFull(board)) {
            displayBoard(board);
            printf("It's a draw!\n");
            break;
        }
    }
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int isWinner(char board[SIZE][SIZE], char mark) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) || 
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)) {
            return 1;
        }
    }
    if ((board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
        (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)) {
        return 1;
    }
    return 0;
}

int isFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X';
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int move = bestMove(board);
    board[move / SIZE][move % SIZE] = 'O';
    printf("AI places 'O' in position: %d\n", move + 1);
}

int bestMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int move = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                int moveValue = minimax(board, 0, 0);
                board[i][j] = ' ';

                if (moveValue > bestValue) {
                    move = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return move;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    if (isWinner(board, 'O'))
        return 10 - depth;
    if (isWinner(board, 'X'))
        return depth - 10;
    if (isFull(board))
        return 0;

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < SIZE; j++)
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    bestValue = (bestValue > minimax(board, depth + 1, 0)) ? bestValue : minimax(board, depth + 1, 0);
                    board[i][j] = ' ';
                }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < SIZE; j++)
                if (board[i][j] == ' ') {
                    board[i][j] = 'X';
                    bestValue = (bestValue < minimax(board, depth + 1, 1)) ? bestValue : minimax(board, depth + 1, 1);
                    board[i][j] = ' ';
                }
        return bestValue;
    }
}