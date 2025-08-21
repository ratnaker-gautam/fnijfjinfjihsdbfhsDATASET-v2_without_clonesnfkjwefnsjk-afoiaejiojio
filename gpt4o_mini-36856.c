//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

// Define the board with an 8x8 grid
char board[BOARD_SIZE][BOARD_SIZE];

// Function declarations
void initializeBoard();
void printBoard();
bool makeMove(int startX, int startY, int endX, int endY);
bool isValidMove(int startX, int startY, int endX, int endY);
void aiMove();
bool checkWin(char player);

int main() {
    initializeBoard();
    printBoard();
    
    int startX, startY, endX, endY;
    char player = 'P'; // Player starts first

    while (true) {
        printf("Your move (format: startX startY endX endY): ");
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (makeMove(startX, startY, endX, endY)) {
            printBoard();
            if (checkWin('P')) {
                printf("Congratulations! You win!\n");
                break;
            }
            aiMove();
            printBoard();
            if (checkWin('A')) {
                printf("AI wins! Better luck next time!\n");
                break;
            }
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    
    return 0;
}

// Initialize the chessboard with pieces
void initializeBoard() {
    const char *pieces = "rnbqkbnrpppppppp                                PPPPPPPP RNBQKBNR";
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = pieces[i * BOARD_SIZE + j];
        }
    }
}

// Print the current state of the chessboard
void printBoard() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to make a move on the board
bool makeMove(int startX, int startY, int endX, int endY) {
    startX = BOARD_SIZE - 1 - startX; // Flipping for player view
    startY -= 1; // Adjusting indices for 0-based array
    endX = BOARD_SIZE - 1 - endX;
    endY -= 1;

    if (isValidMove(startX, startY, endX, endY)) {
        board[endX][endY] = board[startX][startY];
        board[startX][startY] = ' ';
        return true;
    }
    return false;
}

// Basic move validation logic
bool isValidMove(int startX, int startY, int endX, int endY) {
    // A simple check to see if moving to an empty space or capturing
    return (endX >= 0 && endX < BOARD_SIZE && endY >= 0 && endY < BOARD_SIZE &&
            (board[endX][endY] == ' ' || board[endX][endY] >= 'A' && board[endX][endY] <= 'Z')); // Basic check
}

// Simple AI to make random moves
void aiMove() {
    for (int i = 0; i < 1; i++) { 
        int startX = rand() % BOARD_SIZE;
        int startY = rand() % BOARD_SIZE;
        int endX = rand() % BOARD_SIZE;
        int endY = rand() % BOARD_SIZE;

        if (isValidMove(startX, startY, endX, endY) && board[startX][startY] >= 'A' && board[startX][startY] <= 'Z') {
            board[endX][endY] = board[startX][startY];
            board[startX][startY] = ' ';
            printf("AI moved piece from (%d, %d) to (%d, %d)\n", BOARD_SIZE - startX, startY + 1, BOARD_SIZE - endX, endY + 1);
            break; // AI makes one move
        }
    }
}

// Check if a player has won
bool checkWin(char player) {
    // Simplistic check to see if either player's king is missing
    char king = (player == 'P') ? 'K' : 'k';
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == king) {
                return false;
            }
        }
    }
    return true; // King not found
}