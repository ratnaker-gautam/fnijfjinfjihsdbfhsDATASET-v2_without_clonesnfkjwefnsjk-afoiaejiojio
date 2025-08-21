//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: cheerful
#include <stdio.h>

// Stores the state of the chess game
int board[8][8] = {{0, 1, 0, 1, 0, 1, 0, 1},
                   {1, 0, 1, 0, 1, 0, 1, 0},
                   {0, 0, 0, 0, 0, 0, 0, 0},
                   {0, 0, 0, 0, 0, 0, 0, 0},
                   {0, 0, 0, 0, 0, 0, 0, 0},
                   {0, 0, 0, 0, 0, 0, 0, 0},
                   {1, 0, 1, 0, 1, 0, 1, 0},
                   {0, 1, 0, 1, 0, 1, 0, 1}};

// Stores the player's name
char player[100];

// Stores the last move made
char move[20];

// Initialize board
void initializeBoard() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            // Place pawns on second and seventh rank
            if (i == 1 || i == 6) {
                board[i][j] = 1;
            }
        }
    }
    // Place rooks, knights, bishops and queen on first and eighth rank
    for (int i = 0; i < 8; i++) {
        if (i == 0 || i == 7) {
            board[i][0] = board[i][7] = 2; // Rook
            board[i][1] = board[i][6] = 3; // Knight
            board[i][2] = board[i][5] = 4; // Bishop
            board[i][3] = 5; // Queen
            board[i][4] = 6; // King
        }
    }
}

// Print board
void printBoard() {
    printf("   a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < 8; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 0) {
                printf("  ");
            } else {
                printf("%c", board[i][j] + 'a' - 1);
            }
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

// Get player's name
void getPlayerName() {
    printf("Welcome to Chess! What's your name?\n");
    scanf("%s", player);
}

// Get move from player
void getMove() {
    printf("Your move, %s (e.g. e2e4): ", player);
    scanf("%s", move);
}

// Apply move to board
void applyMove() {
    int fromX = move[0] - 'a';
    int fromY = move[1] - '1';
    int toX = move[2] - 'a';
    int toY = move[3] - '1';

    // Check if move is valid
    if (!isValidMove(fromX, fromY, toX, toY)) {
        printf("Invalid move!\n");
        return;
    }

    // Make move
    board[toY][toX] = board[fromY][fromX];
    board[fromY][fromX] = 0;
}

// Check if move is valid
int isValidMove(int fromX, int fromY, int toX, int toY) {
    // Check if from square is empty
    if (board[fromY][fromX] == 0) {
        return 0;
    }

    // Check if to square is occupied by the same color
    if (board[toY][toX] != 0 && board[toY][toX] > 0 == board[fromY][fromX] > 0) {
        return 0;
    }

    // Check if move is valid for piece
    switch (board[fromY][fromX]) {
    case 1: // Pawn
        return pawnIsValidMove(fromX, fromY, toX, toY);
    case 2: // Rook
        return rookIsValidMove(fromX, fromY, toX, toY);
    case 3: // Knight
        return knightIsValidMove(fromX, fromY, toX, toY);
    case 4: // Bishop
        return bishopIsValidMove(fromX, fromY, toX, toY);
    case 5: // Queen
        return queenIsValidMove(fromX, fromY, toX, toY);
    case 6: // King
        return kingIsValidMove(fromX, fromY, toX, toY);
    }

    return 0;
}

// Check if pawn move is valid
int pawnIsValidMove(int fromX, int fromY, int toX, int toY) {
    // Check if move is forward
    if (board[fromY][fromX] > 0) {
        if (toY - fromY <= 1) {
            return 1;
        }
    } else {
        if (fromY - toY <= 1) {
            return 1;
        }
    }

    // Check if capture move is valid
    if (abs(toX - fromX) == 1 && abs(toY - fromY) == 1) {
        return 1;
    }

    return 0;
}

// Check if rook move is valid
int rookIsValidMove(int fromX, int fromY, int toX, int toY) {
    // Check if move is horizontal or vertical
    if (fromX == toX || fromY == toY) {
        return 1;
    }

    return 0;
}

// Check if knight move is valid
int knightIsValidMove(int fromX, int fromY, int toX, int toY) {
    // Check if move is L-shaped
    if (abs(toX - fromX) == 1 && abs(toY - fromY) == 2) {
        return 1;
    } else if (abs(toX - fromX) == 2 && abs(toY - fromY) == 1) {
        return 1;
    }

    return 0;
}

// Check if bishop move is valid
int bishopIsValidMove(int fromX, int fromY, int toX, int toY) {
    // Check if move is diagonal
    if (abs(toX - fromX) == abs(toY - fromY)) {
        return 1;
    }

    return 0;
}

// Check if queen move is valid
int queenIsValidMove(int fromX, int fromY, int toX, int toY) {
    // Check if move is horizontal, vertical or diagonal
    if (rookIsValidMove(fromX, fromY, toX, toY) || bishopIsValidMove(fromX, fromY, toX, toY)) {
        return 1;
    }

    return 0;
}

// Check if king move is valid
int kingIsValidMove(int fromX, int fromY, int toX, int toY) {
    // Check if move is within one square in any direction
    if (abs(toX - fromX) <= 1 && abs(toY - fromY) <= 1) {
        return 1;
    }

    return 0;
}

int main() {
    initializeBoard();
    printBoard();
    getPlayerName();

    while (1) {
        getMove();
        applyMove();
        printBoard();
    }

    return 0;
}