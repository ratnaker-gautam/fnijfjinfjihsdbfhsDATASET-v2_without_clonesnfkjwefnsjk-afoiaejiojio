//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

// Structure to represent a checker piece
typedef struct {
    char color; // 'R' for red, 'B' for black, ' ' for empty
    bool king;  // true if the piece is a king
} Piece;

// Board representation
Piece board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
void initialize_board();
void print_board();
bool move_piece(int startX, int startY, int endX, int endY);
bool is_valid_move(int startX, int startY, int endX, int endY, char playerColor);
bool is_jump_move(int startX, int startY, int endX, int endY);
void crown_king(int x, int y);
bool has_valid_moves(char playerColor);
bool check_winner();

int main() {
    char player = 'R';  // Start with the red player
    int startX, startY, endX, endY;

    initialize_board();

    while (true) {
        print_board();
        printf("Player %c, enter your move (startX startY endX endY): ", player);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (move_piece(startX, startY, endX, endY)) {
            crown_king(endX, endY);
            if (check_winner()) {
                printf("Player %c wins!\n", player);
                break;
            }
            // Switch player
            player = (player == 'R') ? 'B' : 'R';
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}

// Initialize the checkerboard
void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i < 3 && (i + j) % 2 != 0) {
                board[i][j].color = 'B';
                board[i][j].king = false;
            } else if (i > 4 && (i + j) % 2 != 0) {
                board[i][j].color = 'R';
                board[i][j].king = false;
            } else {
                board[i][j].color = ' ';
                board[i][j].king = false;
            }
        }
    }
}

// Print the checkerboard
void print_board() {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j].color);
        }
        printf("\n");
    }
}

// Move a piece from (startX, startY) to (endX, endY)
bool move_piece(int startX, int startY, int endX, int endY) {
    if (!is_valid_move(startX, startY, endX, endY, board[startX][startY].color)) {
        return false;
    }

    // Move piece
    board[endX][endY] = board[startX][startY];
    board[startX][startY].color = ' ';
    board[startX][startY].king = false;

    // Check for jump
    if (is_jump_move(startX, startY, endX, endY)) {
        int jumpedX = (startX + endX) / 2;
        int jumpedY = (startY + endY) / 2;
        board[jumpedX][jumpedY].color = ' '; // Remove jumped piece
    }
    return true;
}

// Validate the move
bool is_valid_move(int startX, int startY, int endX, int endY, char playerColor) {
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return false; // Out of bounds
    }

    if (board[startX][startY].color != playerColor || board[endX][endY].color != ' ') {
        return false; // Not player's piece or destination not empty
    }

    int dx = endX - startX;
    int dy = endY - startY;

    if (abs(dx) == 1 && abs(dy) == 1) {
        return true; // Normal move
    }
    if (is_jump_move(startX, startY, endX, endY)) {
        return true; // Jump move
    }
    
    return false;
}

// Check if the move is a jump
bool is_jump_move(int startX, int startY, int endX, int endY) {
    int dx = endX - startX;
    int dy = endY - startY;
    if (abs(dx) == 2 && abs(dy) == 2) {
        int jumpedX = (startX + endX) / 2;
        int jumpedY = (startY + endY) / 2;
        if (board[jumpedX][jumpedY].color != ' ' && board[jumpedX][jumpedY].color != board[startX][startY].color) {
            return true; // Jump over an opponent's piece
        }
    }
    return false;
}

// Crown a king piece if it reaches the opposite end
void crown_king(int x, int y) {
    if ((board[x][y].color == 'R' && x == 0) || (board[x][y].color == 'B' && x == BOARD_SIZE - 1)) {
        board[x][y].king = true;
    }
}

// Check if the current player has valid moves left
bool has_valid_moves(char playerColor) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].color == playerColor) {
                for (int dx = -2; dx <= 2; dx++) {
                    for (int dy = -2; dy <= 2; dy++) {
                        if (is_valid_move(i, j, i + dx, j + dy, playerColor)) {
                            return true; // Found a valid move
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Check for a winner
bool check_winner() {
    bool redPieces = false, blackPieces = false;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].color == 'R') redPieces = true;
            if (board[i][j].color == 'B') blackPieces = true;
        }
    }
    
    return !(redPieces && blackPieces);
}