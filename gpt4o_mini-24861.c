//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int findBestMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    int winner = 0;
    
    initializeBoard(board);
    
    while (winner == 0 && !isBoardFull(board)) {
        printBoard(board);
        playerMove(board);
        winner = checkWinner(board);
        
        if (winner != 0 || isBoardFull(board)) {
            break;
        }
        
        aiMove(board);
        winner = checkWinner(board);
    }
    
    printBoard(board);
    if (winner == 1) {
        printf("Player (X) wins!\n");
    } else if (winner == -1) {
        printf("AI (O) wins!\n");
    } else {
        printf("It's a draw!\n");
    }
    
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int checkWinner(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
            return board[i][0] == 'X' ? 1 : -1;
        }
        
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
            return board[0][i] == 'X' ? 1 : -1;
        }
    }
    
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        return board[0][0] == 'X' ? 1 : -1;
    }
    
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        return board[0][2] == 'X' ? 1 : -1;
    }
    
    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter row and column (0 to 2) for your move (X): ");
        scanf("%d %d", &row, &col);
        
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X';
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    printf("AI (O) is making a move...\n");
    int bestMove = findBestMove(board);
    board[bestMove / SIZE][bestMove % SIZE] = 'O';
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWinner(board);
    
    if (score == 1) return -1;
    if (score == -1) return 1;
    if (isBoardFull(board)) return 0;
    
    if (isMaximizing) {
        int bestScore = -2;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    int score = minimax(board, depth + 1, 0);
                    board[i][j] = ' ';
                    bestScore = score > bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 2;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X';
                    int score = minimax(board, depth + 1, 1);
                    board[i][j] = ' ';
                    bestScore = score < bestScore ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int findBestMove(char board[SIZE][SIZE]) {
    int bestMove = -1;
    int bestValue = -2;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                int moveValue = minimax(board, 0, 0);
                board[i][j] = ' ';
                
                if (moveValue > bestValue) {
                    bestMove = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    
    return bestMove;
}