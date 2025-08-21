//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define PLAYER_ONE 1
#define PLAYER_TWO 2
#define EMPTY ' '
#define PLAYER_ONE_PIECE 'o'
#define PLAYER_ONE_KING 'O'
#define PLAYER_TWO_PIECE 'x'
#define PLAYER_TWO_KING 'X'

char board[SIZE][SIZE];

void initializeBoard();
void printBoard();
int makeMove(int player, int srcRow, int srcCol, int destRow, int destCol);
int isValidMove(int player, int srcRow, int srcCol, int destRow, int destCol);
int isCaptureMove(int player, int srcRow, int srcCol, int destRow, int destCol);
int isKingRow(int player, int row);
void promoteToKing(int row, int col);
int checkVictory();

int main() {
    initializeBoard();

    int currentPlayer = PLAYER_ONE;
    int srcRow, srcCol, destRow, destCol;

    while (1) {
        printBoard();
        printf("Player %d, choose your piece to move (row col): ", currentPlayer);
        scanf("%d %d", &srcRow, &srcCol);
        printf("Choose where to move it (row col): ");
        scanf("%d %d", &destRow, &destCol);

        if (makeMove(currentPlayer, srcRow, srcCol, destRow, destCol)) {
            if (checkVictory()) {
                printBoard();
                printf("Congratulations Player %d! You have conquered the kingdom!\n", currentPlayer);
                break;
            }
            currentPlayer = (currentPlayer == PLAYER_ONE) ? PLAYER_TWO : PLAYER_ONE;
        } else {
            printf("Invalid Move. Try again.\n");
        }
    }

    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = PLAYER_ONE_PIECE;
                } else if (i > 4) {
                    board[i][j] = PLAYER_TWO_PIECE;
                } else {
                    board[i][j] = EMPTY;
                }
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard() {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int makeMove(int player, int srcRow, int srcCol, int destRow, int destCol) {
    int valid = isValidMove(player, srcRow - 1, srcCol - 1, destRow - 1, destCol - 1);
    if (!valid) {
        return 0;
    }

    // Move the piece
    board[destRow - 1][destCol - 1] = board[srcRow - 1][srcCol - 1];
    board[srcRow - 1][srcCol - 1] = EMPTY;

    // Check for promotion to king
    if (isKingRow(player, destRow - 1)) {
        promoteToKing(destRow - 1, destCol - 1);
    }

    return 1;
}

int isValidMove(int player, int srcRow, int srcCol, int destRow, int destCol) {
    if (srcRow < 0 || srcRow >= SIZE || srcCol < 0 || srcCol >= SIZE ||
        destRow < 0 || destRow >= SIZE || destCol < 0 || destCol >= SIZE) {
        return 0;
    }

    char piece = board[srcRow][srcCol];
    if ((player == PLAYER_ONE && (piece == PLAYER_TWO_PIECE || piece == PLAYER_TWO_KING)) ||
        (player == PLAYER_TWO && (piece == PLAYER_ONE_PIECE || piece == PLAYER_ONE_KING))) {
        return 0;
    }

    if (board[destRow][destCol] != EMPTY) {
        return 0;
    }

    int rowDiff = destRow - srcRow;
    int colDiff = destCol - srcCol;

    if ((player == PLAYER_ONE && rowDiff == 1) || (player == PLAYER_TWO && rowDiff == -1)) {
        if (abs(colDiff) == 1) {
            return 1; // Regular move
        }
    }

    if (isCaptureMove(player, srcRow, srcCol, destRow, destCol)) {
        // Capture logic can be added here if desired
        // For now, we just move the piece
        return 1;
    }

    return 0; // Invalid move
}

int isCaptureMove(int player, int srcRow, int srcCol, int destRow, int destCol) {
    // Determine capture move
    int rowDiff = destRow - srcRow;
    int colDiff = destCol - srcCol;

    int middleRow = srcRow + rowDiff / 2;
    int middleCol = srcCol + colDiff / 2;

    char middlePiece = board[middleRow][middleCol];
    if (player == PLAYER_ONE && (middlePiece == PLAYER_TWO_PIECE || middlePiece == PLAYER_TWO_KING) && 
        abs(rowDiff) == 2 && abs(colDiff) == 2) {
        board[middleRow][middleCol] = EMPTY; // Capture the piece
        return 1;
    }

    if (player == PLAYER_TWO && (middlePiece == PLAYER_ONE_PIECE || middlePiece == PLAYER_ONE_KING) && 
        abs(rowDiff) == 2 && abs(colDiff) == 2) {
        board[middleRow][middleCol] = EMPTY; // Capture the piece
        return 1;
    }
    return 0;
}

int isKingRow(int player, int row) {
    return (player == PLAYER_ONE && row == SIZE - 1) || (player == PLAYER_TWO && row == 0);
}

void promoteToKing(int row, int col) {
    if (board[row][col] == PLAYER_ONE_PIECE) {
        board[row][col] = PLAYER_ONE_KING;
    } else if (board[row][col] == PLAYER_TWO_PIECE) {
        board[row][col] = PLAYER_TWO_KING;
    }
}

int checkVictory() {
    int playerOnePieces = 0;
    int playerTwoPieces = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER_ONE_PIECE || board[i][j] == PLAYER_ONE_KING) {
                playerOnePieces++;
            } else if (board[i][j] == PLAYER_TWO_PIECE || board[i][j] == PLAYER_TWO_KING) {
                playerTwoPieces++;
            }
        }
    }
    return (playerOnePieces == 0 || playerTwoPieces == 0);
}