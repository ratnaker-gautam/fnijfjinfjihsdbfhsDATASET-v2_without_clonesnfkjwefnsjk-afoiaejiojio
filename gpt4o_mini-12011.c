//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *cb) {
    const char *setup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(cb->board[i], setup[i], BOARD_SIZE);
    }
}

void printBoard(const ChessBoard *cb) {
    printf("  a b c d e f g h\n");
    printf("  -----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d| ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", cb->board[i][j]);
        }
        printf("|\n");
    }
    printf("  -----------------\n");
}

int isMoveValid(const ChessBoard *cb, const char *move, char player) {
    // Basic validation: Make sure move length is correct and parse it
    if (strlen(move) != 5) return 0;

    // Convert characters to board indices
    int startRow = 8 - (move[1] - '0');
    int startCol = move[0] - 'a';
    int endRow = 8 - (move[3] - '0');
    int endCol = move[2] - 'a';

    // Ensure starting and ending positions are within bounds
    if (startRow < 0 || startRow >= BOARD_SIZE || startCol < 0 || startCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return 0;
    }

    // Ensure the move starts from the right player's piece
    if ((cb->board[startRow][startCol] >= 'a' && cb->board[startRow][startCol] <= 'z' && player == 'W') ||
        (cb->board[startRow][startCol] >= 'A' && cb->board[startRow][startCol] <= 'Z' && player == 'B')) {
        return 0;
    }

    // Specific piece movement logic can be added here
    
    // For now, consider the move legal if all checks pass
    return 1;
}

void movePiece(ChessBoard *cb, const char *move) {
    int startRow = 8 - (move[1] - '0');
    int startCol = move[0] - 'a';
    int endRow = 8 - (move[3] - '0');
    int endCol = move[2] - 'a';

    cb->board[endRow][endCol] = cb->board[startRow][startCol];
    cb->board[startRow][startCol] = '.';
}

void playGame() {
    ChessBoard cb;
    initializeBoard(&cb);
    printBoard(&cb);

    char currentPlayer = 'W';
    char move[6];

    while (1) {
        printf("Player %c, enter your move (e.g., e2-e4): ", currentPlayer);
        fgets(move, sizeof(move), stdin);
        move[strcspn(move, "\n")] = 0; // Remove newline

        if (isMoveValid(&cb, move, currentPlayer)) {
            movePiece(&cb, move);
            printBoard(&cb);

            // Switch players
            currentPlayer = (currentPlayer == 'W') ? 'B' : 'W'; 
        } else {
            printf("Invalid move, please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Chess Game!\n");
    printf("Starting the game...\n\n");
    playGame();
    return 0;
}