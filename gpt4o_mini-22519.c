//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void movePiece(char board[BOARD_SIZE][BOARD_SIZE], int startX, int startY, int endX, int endY);
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int startX, int startY, int endX, int endY, char player);
int isKing(int row, char player);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    
    char player = 'W'; // W for White, B for Black
    int startX, startY, endX, endY;

    while (1) {
        printBoard(board);
        printf("Player %c, enter your move (format: startX startY endX endY): ", player);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (isValidMove(board, startX, startY, endX, endY, player)) {
            movePiece(board, startX, startY, endX, endY);
            // Switch player
            player = (player == 'W') ? 'B' : 'W';
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else if (i < 3) {
                board[i][j] = 'B'; // Black pieces
            } else if (i > 4) {
                board[i][j] = 'W'; // White pieces
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n   0 1 2 3 4 5 6 7\n");
    printf("  -----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d| ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf("  -----------------\n");
}

void movePiece(char board[BOARD_SIZE][BOARD_SIZE], int startX, int startY, int endX, int endY) {
    // Move the piece
    char piece = board[startX][startY];
    board[endX][endY] = piece;
    board[startX][startY] = ' ';

    // Check for king promotion
    if (isKing(endX, piece)) {
        board[endX][endY] = piece == 'W' ? 'K' : 'k'; // W for white king, B for black king
    }
}

int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], 
                int startX, int startY, 
                int endX, int endY, 
                char player) {
    // Check if the start and end coordinates are within bounds
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE || 
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }

    // Check if the starting square has the player's piece
    if (board[startX][startY] != player && board[startX][startY] != player + 32) {
        return 0; // Include lowercase for kings
    }

    // Calculate the move direction
    int dir = (player == 'W') ? -1 : 1; // White moves up, Black moves down
    int rowDiff = endX - startX;
    int colDiff = endY - startY;

    // Basic move validation
    if (abs(rowDiff) == 1 && abs(colDiff) == 1 && board[endX][endY] == ' ') {
        return 1; // Simple move
    }

    // Validate jump move (capture)
    if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
        int midX = startX + dir;
        int midY = startY + ((endY - startY) > 0 ? 1 : -1);
        if (board[midX][midY] != ' ' && board[midX][midY] != player &&
            board[midX][midY] != player + 32) {
            return 1; // Valid jump
        }
    }

    return 0; // Invalid move otherwise
}

int isKing(int row, char player) {
    return (player == 'W' && row == 0) || (player == 'B' && row == BOARD_SIZE - 1);
}