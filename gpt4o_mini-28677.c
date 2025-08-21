//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

// Representation of the chess board and pieces
char board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the chess board
void initBoard() {
    const char* initial[] = {
        "rnbqkbnr", // Black pieces
        "pppppppp", // Black pawns
        "        ", // Empty row
        "        ", // Empty row
        "        ", // Empty row
        "        ", // Empty row
        "PPPPPPPP", // White pawns
        "RNBQKBNR"  // White pieces
    };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(board[i], initial[i], BOARD_SIZE);
    }
}

// Function to print the board
void printBoard() {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

// Function to move a piece from one square to another
bool movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return false; // Move is out of bounds
    }
    
    char piece = board[fromRow][fromCol];
    if (piece == ' ') {
        return false; // No piece to move
    }
    
    // Move the piece
    board[toRow][toCol] = piece;
    board[fromRow][fromCol] = ' ';
    return true;
}

// Function to parse user input for move
bool parseMove(char* input, int* fromRow, int* fromCol, int* toRow, int* toCol) {
    if (strlen(input) != 5) {
        return false; // Invalid input length
    }

    *fromCol = input[0] - 'a';
    *fromRow = BOARD_SIZE - (input[1] - '0');
    *toCol = input[3] - 'a';
    *toRow = BOARD_SIZE - (input[4] - '0');

    return (*fromCol >= 0 && *fromCol < BOARD_SIZE &&
            *fromRow >= 0 && *fromRow < BOARD_SIZE &&
            *toCol >= 0 && *toCol < BOARD_SIZE &&
            *toRow >= 0 && *toRow < BOARD_SIZE);
}

// Function to execute the player's turn with input
void playerTurn() {
    char input[6];
    int fromRow, fromCol, toRow, toCol;

    printf("Enter your move (e.g., e2 e4): ");
    fgets(input, sizeof(input), stdin);
    if (parseMove(input, &fromRow, &fromCol, &toRow, &toCol)) {
        if (movePiece(fromRow, fromCol, toRow, toCol)) {
            printf("Move executed: %s\n", input);
        } else {
            printf("Invalid move!\n");
        }
    } else {
        printf("Invalid input format!\n");
    }
}

// An example AI function to randomly select a move (very basic)
void aiTurn() {
    int fromRow, fromCol, toRow, toCol;

    // Randomly pick a piece to move
    while (true) {
        fromRow = rand() % BOARD_SIZE;
        fromCol = rand() % BOARD_SIZE;
        toRow = rand() % BOARD_SIZE;
        toCol = rand() % BOARD_SIZE;

        if (movePiece(fromRow, fromCol, toRow, toCol)) {
            printf("AI moved piece from %d%d to %d%d\n", fromCol + 'a', BOARD_SIZE - fromRow, 
                   toCol + 'a', BOARD_SIZE - toRow);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();

    while (true) {
        printBoard();
        playerTurn();
        aiTurn();
    }

    return 0;
}