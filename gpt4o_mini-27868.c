//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define COMPUTER 'O'
#define EMPTY ' '

char board[3][3];
int moves = 0;

// Function prototypes
void initializeBoard();
void printBoard();
int checkWin(char symbol);
int isBoardFull();
void playerTurn();
void computerTurn();
int minimax(int depth, int isMaximizing);
int findBestMove();

// Main function
int main() {
    initializeBoard();
    
    printf("Welcome to bespectacled Tic Tac Toe!\n");
    while (1) {
        printBoard();
        if (checkWin(PLAYER)) {
            printf("Congratulations! You won!\n");
            break;
        }
        if (isBoardFull()) {
            printf("It's a tie!\n");
            break;
        }

        playerTurn();
        moves++;

        if (checkWin(PLAYER)) {
            printBoard();
            printf("Congratulations! You won!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a tie!\n");
            break;
        }

        computerTurn();
        moves++;

        if (checkWin(COMPUTER)) {
            printBoard();
            printf("Oh no! The computer won!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("It's a tie!\n");
            break;
        }
    }
    
    printBoard();
    printf("Thanks for playing!\n");
    return 0;
}

// Function to initialize the board
void initializeBoard() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = EMPTY;
}

// Function to print the current state of the board
void printBoard() {
    system("clear"); // Clear the console for better view
    printf("Current Board:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
}

// Check for a win condition
int checkWin(char symbol) {
    for (int i = 0; i < 3; i++)
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) 
            return 1; // Row
    for (int i = 0; i < 3; i++)
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            return 1; // Column
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return 1; // Diagonal
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return 1; // Reverse diagonal
    return 0; // No win
}

// Check if the board is full
int isBoardFull() {
    return moves >= 9; // 9 moves possible
}

// Player's turn to pick a cell
void playerTurn() {
    int row, col;
    while (1) {
        printf("Your turn! Enter row (0-2) and column (0-2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

// Computer's turn to pick a cell
void computerTurn() {
    int bestMove = findBestMove();
    board[bestMove / 3][bestMove % 3] = COMPUTER;
    printf("Computer played at position: %d\n", bestMove);
}

// Minimax algorithm to find the best move for the computer
int minimax(int depth, int isMaximizing) {
    if (checkWin(COMPUTER)) return 10 - depth; // Computer wins
    if (checkWin(PLAYER)) return depth - 10; // Player wins
    if (isBoardFull()) return 0; // Tie

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = COMPUTER;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > bestScore) bestScore = score;
                }
            }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < bestScore) bestScore = score;
                }
            }
        return bestScore;
    }
}

// Function to find the best move for the computer
int findBestMove() {
    int bestScore = -1000;
    int move = -1;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = COMPUTER;
                int score = minimax(0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    move = i * 3 + j;
                }
            }
        }
    return move;
}