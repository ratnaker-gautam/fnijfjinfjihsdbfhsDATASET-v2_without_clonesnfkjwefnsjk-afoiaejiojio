//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define PLAYER1 'R'  // Player 1 uses red pieces
#define PLAYER2 'B'  // Player 2 uses black pieces
#define EMPTY '.'     // Empty squares on the board

char board[BOARD_SIZE][BOARD_SIZE];

// Function declarations
void initializeBoard();
void printBoard();
int isValidMove(int, int, int, int, char);
void movePiece(int, int, int, int, char);
int isGameOver(char);
void playCheckers();

int main() {
    printf("Welcome to the Energetic C Checkers Game! Let the fun begin!\n");
    playCheckers();
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {  // Only fill the dark squares
                if (i < 3) {
                    board[i][j] = PLAYER1;  // Player 1 pieces
                } else if (i > 4) {
                    board[i][j] = PLAYER2;  // Player 2 pieces
                } else {
                    board[i][j] = EMPTY;     // Empty squares
                }
            } else {
                board[i][j] = EMPTY;         // Empty squares
            }
        }
    }
}

void printBoard() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int fromX, int fromY, int toX, int toY, char player) {
    int direction = (player == PLAYER1) ? 1 : -1;  // Player 1 moves down; Player 2 moves up
    if (toX < 0 || toX >= BOARD_SIZE || toY < 0 || toY >= BOARD_SIZE) return 0; // Out of bounds
    if (board[toX][toY] != EMPTY) return 0; // Destination must be empty

    // Basic movement checks (one square diagonal)
    if (fromX + direction == toX && (fromY + 1 == toY || fromY - 1 == toY)) return 1;

    // Check for jumps
    int jumpX = (fromX + toX) / 2;
    int jumpY = (fromY + toY) / 2;

    if (fromX + 2 * direction == toX && (fromY + 2 == toY || fromY - 2 == toY)) {
        if (board[jumpX][jumpY] != EMPTY && board[jumpX][jumpY] != player) {
            return 1;  // A valid jump
        }
    }
    return 0;
}

void movePiece(int fromX, int fromY, int toX, int toY, char player) {
    board[toX][toY] = player;
    board[fromX][fromY] = EMPTY;

    // Jump move handling
    int jumpX = (fromX + toX) / 2;
    int jumpY = (fromY + toY) / 2;
    if (abs(fromX - toX) == 2) {
        board[jumpX][jumpY] = EMPTY;  // Remove jumped piece
    }
}

int isGameOver(char player) {
    char opponent = (player == PLAYER1) ? PLAYER2 : PLAYER1;

    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            if (board[x][y] == opponent) {
                for (int dx = -2; dx <= 2; dx += 2) {
                    for (int dy = -2; dy <= 2; dy += 2) {
                        if (isValidMove(x, y, x + dx, y + dy, opponent)) {
                            return 0; // Player can still move
                        }
                    }
                }
            }
        }
    }
    return 1; // The game is over
}

void playCheckers() {
    char currentPlayer = PLAYER1;
    int fromX, fromY, toX, toY;

    initializeBoard();
    
    while (!isGameOver(currentPlayer)) {
        printBoard();
        printf("Player %c, enter your move (from x,y to x,y): ", currentPlayer);
        scanf("%d %d %d %d", &fromX, &fromY, &toX, &toY);
        
        if (isValidMove(fromX, fromY, toX, toY, currentPlayer)) {
            movePiece(fromX, fromY, toX, toY, currentPlayer);
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1; // Switch player
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    
    printf("Game Over! Player %c wins!\n", (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1);
}