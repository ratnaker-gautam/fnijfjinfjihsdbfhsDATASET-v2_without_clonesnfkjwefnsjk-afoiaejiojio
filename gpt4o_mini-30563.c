//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: beginner-friendly
#include <stdio.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE], char player);
int isDraw(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int getBestMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = 'X'; // Player is X, AI is O
    initializeBoard(board);
    
    while (1) {
        displayBoard(board);
        if (currentPlayer == 'X') {
            playerMove(board);
        } else {
            aiMove(board);
        }
        
        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }
        
        if (isDraw(board)) {
            displayBoard(board);
            printf("It's a draw!\n");
            break;
        }
        
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X'; // Switch players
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

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        // Check rows and columns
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

int isDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0; // If there's an empty space, it's not a draw
            }
        }
    }
    return 1; // No empty spaces left
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    printf("Enter your move (row and column: 1-3): ");
    while (1) {
        scanf("%d %d", &row, &col);
        row--; col--; // Adjust for 0-based index
        
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X'; // Player's choice
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int move = getBestMove(board);
    board[move / SIZE][move % SIZE] = 'O'; // AI's choice
}

int getBestMove(char board[SIZE][SIZE]) {
    int bestVal = -1000;
    int bestMove = -1;

    // Check all possible moves and use minimax
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O'; // AI trying this move
                int moveVal = minimax(board, 0, 0);
                board[i][j] = ' '; // Undo the move
                
                if (moveVal > bestVal) {
                    bestMove = i * SIZE + j; // Store the move
                    bestVal = moveVal;
                }
            }
        }
    }
    
    return bestMove;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    if (checkWin(board, 'O')) return 10 - depth; // AI wins
    if (checkWin(board, 'X')) return depth - 10; // Player wins
    if (isDraw(board)) return 0; // Draw

    if (isMaximizing) {
        int bestVal = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O'; // AI move
                    bestVal = bestVal > minimax(board, depth + 1, 0) ? bestVal : minimax(board, depth + 1, 0);
                    board[i][j] = ' '; // Undo
                }
            }
        }
        return bestVal;
    } else {
        int bestVal = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X'; // Player move
                    bestVal = bestVal < minimax(board, depth + 1, 1) ? bestVal : minimax(board, depth + 1, 1);
                    board[i][j] = ' '; // Undo
                }
            }
        }
        return bestVal;
    }
}