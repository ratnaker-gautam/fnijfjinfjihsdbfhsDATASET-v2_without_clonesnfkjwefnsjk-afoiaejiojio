//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: thoughtful
#include <stdio.h>
#include <stdbool.h>

// A 2D array to represent the checkers board
int board[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0}
};

// Function to print the board
void printBoard(int board[8][8]) {
    printf("-----\n");
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    printf("-----\n");
}

// Function to check if a player can make a move
bool canMakeMove(int board[8][8], int player, int row, int col) {
    if (board[row][col] == 0) {
        return true;
    } else if (board[row][col] == player) {
        return true;
    } else {
        return false;
    }
}

// Function to make a move on the board
void makeMove(int board[8][8], int player, int row, int col) {
    if (canMakeMove(board, player, row, col)) {
        board[row][col] = player;
    } else {
        printf("Invalid move!\n");
    }
}

// Function to check if a player has won the game
bool hasWon(int board[8][8], int player) {
    for (int i = 0; i < 8; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
        if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
            return true;
        }
        if (board[6][6] == player && board[6][5] == player && board[6][4] == player) {
            return true;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
        if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
            return true;
        }
        if (board[6][6] == player && board[6][5] == player && board[6][4] == player) {
            return true;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return true;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return true;
        }
        if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
            return true;
        }
        if (board[6][6] == player && board[6][5] == player && board[6][4] == player) {
            return true;
        }
    }
    return false;
}

// Function to check if the game is a draw
bool isDraw(int board[8][8]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}

// Function to print the winner of the game
void printWinner(int board[8][8]) {
    if (hasWon(board, 1)) {
        printf("Black wins!\n");
    } else if (hasWon(board, 2)) {
        printf("White wins!\n");
    } else if (isDraw(board)) {
        printf("It's a draw!\n");
    }
}

// Function to check if the game is over
bool isOver(int board[8][8]) {
    if (hasWon(board, 1) || hasWon(board, 2) || isDraw(board)) {
        return true;
    }
    return false;
}

// Function to play the game
void playCheckers() {
    int player = 1; // Black starts
    int row = 0;
    int col = 0;
    int move;
    while (!isOver(board)) {
        printBoard(board);
        printf("Player %d's turn. Choose a row and column (0-7): ", player);
        scanf("%d %d", &row, &col);
        if (row < 0 || row > 7 || col < 0 || col > 7) {
            printf("Invalid input. Please try again.\n");
        } else if (canMakeMove(board, player, row, col)) {
            move = board[row][col];
            makeMove(board, player, row, col);
            player = 3 - player; // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    printWinner(board);
}

int main() {
    playCheckers();
    return 0;
}