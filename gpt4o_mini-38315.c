//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Function to initialize the chessboard
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    const char *pieces[] = {
        "r", "n", "b", "q", "k", "p",     // Black pieces
        ".", ".", ".", ".", ".", ".", ".", ".", ".", // Empty squares
        "P", "N", "B", "Q", "K", "R"      // White pieces
    };

    // Place pieces on the board
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (i == 0) {
                board[i][j] = pieces[j]; // Black pieces
            } else if (i == 1) {
                board[i][j] = pieces[7]; // Black pawns
            } else if (i == 6) {
                board[i][j] = pieces[13]; // White pawns
            } else if (i == 7) {
                board[i][j] = pieces[j + 7]; // White pieces
            } else {
                board[i][j] = '.';
            }
        }
    }
}

// Function to print the chessboard
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < BOARD_SIZE; ++i) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to convert coordinates from chess notation to array indices
void convertCoords(const char *move, int *fromX, int *fromY, int *toX, int *toY) {
    *fromX = 8 - (move[1] - '0'); // Row conversion
    *fromY = move[0] - 'a'; // Column conversion
    *toX = 8 - (move[4] - '0'); // Row conversion
    *toY = move[3] - 'a'; // Column conversion
}

// Function to make a move on the board
int makeMove(char board[BOARD_SIZE][BOARD_SIZE], const char *move) {
    int fromX, fromY, toX, toY;
    convertCoords(move, &fromX, &fromY, &toX, &toY);
    
    // Basic validation; should add more complex rules in a full engine
    if (fromX >= 0 && fromX < BOARD_SIZE && fromY >= 0 && fromY < BOARD_SIZE &&
        toX >= 0 && toX < BOARD_SIZE && toY >= 0 && toY < BOARD_SIZE &&
        board[fromX][fromY] != '.') {
        board[toX][toY] = board[fromX][fromY];
        board[fromX][fromY] = '.';
        return 1; // Move successful
    }
    return 0; // Move failed
}

// Main function
int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    printBoard(board);

    char move[10];
    while (1) {
        printf("Enter your move (e.g. e2 e4), or 'quit' to exit: ");
        fgets(move, sizeof(move), stdin);
        move[strcspn(move, "\n")] = 0; // Remove newline from input
        
        // Check if the user wants to quit
        if (strcmp(move, "quit") == 0) {
            break;
        }

        if (makeMove(board, move)) {
            printBoard(board);
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }

    return 0;
}