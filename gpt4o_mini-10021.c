//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X', ai = 'O';

void initializeBoard() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            board[row][col] = ' ';
        }
    }
}

void printBoard() {
    printf("\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf(" %c ", board[row][col]);
            if (col < SIZE - 1) printf("|");
        }
        printf("\n");
        if (row < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

bool isMoveValid(int row, int col) {
    return (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ');
}

bool checkWin(char mark) {
    for (int row = 0; row < SIZE; row++) {
        if (board[row][0] == mark && board[row][1] == mark && board[row][2] == mark) 
            return true;
    }
   
    for (int col = 0; col < SIZE; col++) {
        if (board[0][col] == mark && board[1][col] == mark && board[2][col] == mark) 
            return true;
    }
    
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) 
        return true;
    
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) 
        return true;
    
    return false;
}

bool isDraw() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board[row][col] == ' ') {
                return false; // Empty space found
            }
        }
    }
    return true; // No empty space left
}

int minimax(bool isAiTurn) {
    if (checkWin(ai)) return 10;
    if (checkWin(player)) return -10;
    if (isDraw()) return 0;

    if (isAiTurn) {
        int bestScore = -1000; // Find the maximum score
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                if (isMoveValid(row, col)) {
                    board[row][col] = ai; // Make the move
                    int score = minimax(false);
                    board[row][col] = ' '; // Undo the move
                    if (score > bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000; // Find the minimum score
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                if (isMoveValid(row, col)) {
                    board[row][col] = player; // Make the move
                    int score = minimax(true);
                    board[row][col] = ' '; // Undo the move
                    if (score < bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestScore = -1000;
    int moveRow = -1, moveCol = -1;
    
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (isMoveValid(row, col)) {
                board[row][col] = ai; // Make the move
                int score = minimax(false);
                board[row][col] = ' '; // Undo the move
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = row;
                    moveCol = col;
                }
            }
        }
    }
    board[moveRow][moveCol] = ai;
}

int main() {
    int row, col;
    char repeat;

    do {
        initializeBoard();
        printf("Welcome to Tic Tac Toe!\n");
        printBoard();

        while (true) {
            // Player's move
            printf("Player %c, enter your move (row and column): ", player);
            scanf("%d %d", &row, &col);
            if (isMoveValid(row, col)) {
                board[row][col] = player;
                printBoard();

                if (checkWin(player)) {
                    printf("Player %c wins!\n", player);
                    break;
                }
                if (isDraw()) {
                    printf("The game is a draw!\n");
                    break;
                }

                // AI's move
                aiMove();
                printBoard();

                if (checkWin(ai)) {
                    printf("Player %c wins!\n", ai);
                    break;
                }
                if (isDraw()) {
                    printf("The game is a draw!\n");
                    break;
                }
            } else {
                printf("Invalid move! Try again.\n");
            }
        }

        printf("Do you want to play again? (y/n): ");
        getchar(); // To capture newline character after scanf
        scanf("%c", &repeat);
    } while (repeat == 'y' || repeat == 'Y');

    printf("Thank you for playing!\n");
    return 0;
}