//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Board size
#define SIZE 8

// Player types
#define EMPTY 0
#define BLACK 1
#define WHITE 2

// Game state
#define PLAYING 0
#define BLACK_WIN 1
#define WHITE_WIN 2

// Function prototypes
void printBoard(int board[SIZE][SIZE]);
int checkMove(int board[SIZE][SIZE], int player, int fromRow, int fromCol, int toRow, int toCol);
void makeMove(int board[SIZE][SIZE], int player, int fromRow, int fromCol, int toRow, int toCol);
int checkWin(int board[SIZE][SIZE]);

int main() {
    // Create the game board
    int board[SIZE][SIZE] = {
        {EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK},
        {BLACK, EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK, EMPTY},
        {EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY},
        {EMPTY, WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY, WHITE},
        {WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY}
    };

    // Print the initial board
    printBoard(board);

    // Game loop
    int player = BLACK;
    int gameState = PLAYING;
    while (gameState == PLAYING) {
        // Get the player's move
        int fromRow, fromCol, toRow, toCol;
        printf("Player %d, enter your move (from row, from column, to row, to column): ", player);
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

        // Check if the move is valid
        int validMove = checkMove(board, player, fromRow, fromCol, toRow, toCol);
        if (!validMove) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        makeMove(board, player, fromRow, fromCol, toRow, toCol);

        // Print the updated board
        printBoard(board);

        // Check if the game is over
        gameState = checkWin(board);
    }

    // Print the game result
    if (gameState == BLACK_WIN) {
        printf("Black wins!\n");
    } else if (gameState == WHITE_WIN) {
        printf("White wins!\n");
    }

    return 0;
}

void printBoard(int board[SIZE][SIZE]) {
    printf("  ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            switch (board[i][j]) {
                case EMPTY:
                    printf("  ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
            }
        }
        printf("\n");
    }
}

int checkMove(int board[SIZE][SIZE], int player, int fromRow, int fromCol, int toRow, int toCol) {
    // Check if the from and to squares are within the board
    if (fromRow < 0 || fromRow >= SIZE || fromCol < 0 || fromCol >= SIZE ||
        toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) {
        return 0;
    }

    // Check if the from square is occupied by the player's piece
    if (board[fromRow][fromCol] != player) {
        return 0;
    }

    // Check if the to square is empty
    if (board[toRow][toCol] != EMPTY) {
        return 0;
    }

    // Check if the move is a diagonal move
    if (fromRow != toRow && fromCol != toCol) {
        return 0;
    }

    // Check if the move is a forward move for the player
    if (player == BLACK && toRow < fromRow) {
        return 0;
    } else if (player == WHITE && toRow > fromRow) {
        return 0;
    }

    // Check if the move is a jump move
    if (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 2) {
        int jumpRow = (fromRow + toRow) / 2;
        int jumpCol = (fromCol + toCol) / 2;
        if (board[jumpRow][jumpCol] == EMPTY) {
            return 0;
        } else if (board[jumpRow][jumpCol] == player) {
            return 0;
        }
    }

    // If all checks pass, the move is valid
    return 1;
}

void makeMove(int board[SIZE][SIZE], int player, int fromRow, int fromCol, int toRow, int toCol) {
    // Move the piece from the from square to the to square
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = EMPTY;

    // Check if the piece has become a king
    if (player == BLACK && toRow == 0) {
        board[toRow][toCol] = BLACK | 4;
    } else if (player == WHITE && toRow == SIZE - 1) {
        board[toRow][toCol] = WHITE | 4;
    }

    // Check if a jump move was made
    if (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 2) {
        int jumpRow = (fromRow + toRow) / 2;
        int jumpCol = (fromCol + toCol) / 2;
        board[jumpRow][jumpCol] = EMPTY;
    }
}

int checkWin(int board[SIZE][SIZE]) {
    // Check if there are any black pieces left on the board
    int blackCount = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == BLACK) {
                blackCount++;
            }
        }
    }

    // Check if there are any white pieces left on the board
    int whiteCount = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == WHITE) {
                whiteCount++;
            }
        }
    }

    // If there are no black pieces left, white wins
    if (blackCount == 0) {
        return WHITE_WIN;
    }

    // If there are no white pieces left, black wins
    if (whiteCount == 0) {
        return BLACK_WIN;
    }

    // If there are still pieces of both colors on the board, the game is still playing
    return PLAYING;
}