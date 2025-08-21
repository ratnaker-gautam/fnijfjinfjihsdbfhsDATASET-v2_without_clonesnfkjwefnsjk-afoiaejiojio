//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

// Function prototypes
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int checkWin(char board[BOARD_SIZE][BOARD_SIZE]);
int isFull(char board[BOARD_SIZE][BOARD_SIZE]);
void playerMove(char board[BOARD_SIZE][BOARD_SIZE], char player);
void aiMove(char board[BOARD_SIZE][BOARD_SIZE], char aiPlayer);
int minimax(char board[BOARD_SIZE][BOARD_SIZE], int depth, int isMaximizing);
int evaluateBoard(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    char player = 'X';
    char aiPlayer = 'O';
    int gameResult;

    printf("Welcome to Tic Tac Toe!\n\n");

    while (1) {
        printBoard(board);
        
        if (checkWin(board) != 0) {
            printf("Game Over! Player %c wins!\n", checkWin(board));
            break;
        }
        
        if (isFull(board)) {
            printf("It's a Draw!\n");
            break;
        }

        playerMove(board, player);
        
        if (checkWin(board) != 0) {
            printBoard(board);
            printf("Game Over! Player %c wins!\n", checkWin(board));
            break;
        }

        if (isFull(board)) {
            printBoard(board);
            printf("It's a Draw!\n");
            break;
        }

        aiMove(board, aiPlayer);
    }

    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            board[i][j] = ' ';
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("Current board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf(" ");
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < BOARD_SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < BOARD_SIZE - 1) {
            printf("-----------\n");
        }
    }
    printf("\n");
}

int checkWin(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
            return board[i][0];
    
    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++)
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ')
            return board[0][j];

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ')
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
        return board[0][2];

    return 0; // No winner yet
}

int isFull(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (board[i][j] == ' ')
                return 0; // There is still an empty cell
    return 1; // The board is full
}

void playerMove(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    int row, col;
    while (1) {
        printf("Player %c, enter your move (row and column 0-2): ", player);
        scanf("%d %d", &row, &col);
        
        if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == ' ') {
            board[row][col] = player;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void aiMove(char board[BOARD_SIZE][BOARD_SIZE], char aiPlayer) {
    int bestScore = -1000;
    int moveRow = -1, moveCol = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = aiPlayer;
                int score = minimax(board, 0, 0);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    
    board[moveRow][moveCol] = aiPlayer;
    printf("AI places %c at (%d, %d)\n", aiPlayer, moveRow, moveCol);
}

int minimax(char board[BOARD_SIZE][BOARD_SIZE], int depth, int isMaximizing) {
    int score = evaluateBoard(board);
    if (score == 10) return score - depth; // AI wins
    if (score == -10) return score + depth; // Player wins
    if (isFull(board)) return 0; // Draw

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    bestScore = fmax(bestScore, minimax(board, depth + 1, 0));
                    board[i][j] = ' ';
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X';
                    bestScore = fmin(bestScore, minimax(board, depth + 1, 1));
                    board[i][j] = ' ';
                }
            }
        }
        return bestScore;
    }
}

int evaluateBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++)
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == 'O') return 10;
            if (board[i][0] == 'X') return -10;
        }

    for (int j = 0; j < BOARD_SIZE; j++)
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            if (board[0][j] == 'O') return 10;
            if (board[0][j] == 'X') return -10;
        }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == 'O') return 10;
        if (board[0][0] == 'X') return -10;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == 'O') return 10;
        if (board[0][2] == 'X') return -10;
    }
    return 0; // Neutral score
}