//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for the CheckerBoard
typedef struct {
    int board[8][8];
    int player;
} CheckerBoard;

// Define the structure for the CheckerMove
typedef struct {
    int row;
    int col;
    int toRow;
    int toCol;
} CheckerMove;

// Function to initialize the CheckerBoard
void initializeCheckerBoard(CheckerBoard* board) {
    // Initialize the board with empty spaces
    memset(board->board, 0, sizeof(board->board));
    
    // Set the starting player
    board->player = 1;
}

// Function to handle player move
void handleMove(CheckerBoard* board, CheckerMove move) {
    // Check if the move is valid
    if (move.row < 0 || move.row > 7 || move.col < 0 || move.col > 7 ||
       !isValidMove(board, move.row, move.col) ||
       !isValidMove(board, move.toRow, move.toCol) ||
        board->board[move.row][move.col]!= 0 ||
        board->board[move.toRow][move.toCol]!= 0) {
        printf("Invalid move!\n");
        return;
    }
    
    // Update the board with the move
    board->board[move.row][move.col] = 0;
    board->board[move.toRow][move.toCol] = board->player;
    
    // Switch player
    board->player *= -1;
}

// Function to check if a move is valid
int isValidMove(CheckerBoard* board, int row, int col) {
    // Check if the piece can move diagonally
    if (row - col == 2 || row + col == 2) {
        int diag = board->board[row][col];
        int moveDiag = board->board[row + diag][col + diag];
        int moveDiagOpp = board->board[row - diag][col - diag];
        
        // Check if the move is valid
        if (moveDiag == 0 && moveDiagOpp == 0) {
            return 1;
        }
    }
    
    // Check if the piece can move horizontally or vertically
    if (row - col == 1 || row + col == 1) {
        int moveHoriz = board->board[row][col];
        int moveVert = board->board[row + (row - col)][col + (row - col)];
        int moveVertOpp = board->board[row - (row - col)][col - (row - col)];
        
        // Check if the move is valid
        if (moveHoriz == 0 && moveVert == 0 && moveVertOpp == 0) {
            return 1;
        }
    }
    
    // If the move is not valid, return 0
    return 0;
}

// Function to check if the game is over
int isGameOver(CheckerBoard* board) {
    // Check if there are any pieces left on the board
    if (memcmp(board->board, 0, sizeof(board->board))!= 0) {
        return 0;
    }
    
    // Check if there is a winner
    if (board->player == -1) {
        return 1;
    }
    
    // If no pieces are left on the board and there is no winner, game is a tie
    return 2;
}

// Function to print the game board
void printBoard(CheckerBoard* board) {
    // Print the initial board state
    printf("   |   |   \n");
    printf("   |   |   \n");
    printf("---|---|---\n");
    printf("   |   |   \n");
    printf("   |   |   \n");
    printf("   |   |   \n");
    printf("   |   |   \n");
    printf("---|---|---\n");
    
    // Print the game board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board->board[i][j] == 1) {
                printf("O ");
            } else if (board->board[i][j] == -1) {
                printf("X ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

// Function to print the game winner
void printWinner(int winner) {
    // Print the winner message
    if (winner == 1) {
        printf("Player 1 wins!\n");
    } else if (winner == 2) {
        printf("Game tied!\n");
    }
}

// Main function
int main() {
    // Create the CheckerBoard
    CheckerBoard board;
    initializeCheckerBoard(&board);
    
    // Print the initial board state
    printf("Initial board state:\n");
    printBoard(&board);
    
    // Loop until the game is over
    while (!isGameOver(&board)) {
        // Get player input
        int moveRow, moveCol;
        printf("Enter row (1-8) and column (1-8): ");
        scanf("%d %d", &moveRow, &moveCol);
        
        // Handle player move
        CheckerMove move;
        move.row = moveRow;
        move.col = moveCol;
        handleMove(&board, move);
        
        // Print the updated board state
        printf("\n");
        printBoard(&board);
    }
    
    // Print the game winner
    int winner = isGameOver(&board);
    printWinner(winner);
    
    // Clean up the memory used by the CheckerBoard and CheckerMove structures
    free(board.board);
    free(board.player);
    
    return 0;
}