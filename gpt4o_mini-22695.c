//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

char* pieceStr[] = { " ", "P", "N", "B", "R", "Q", "K", "p", "n", "b", "r", "q", "k" }; // 0: empty, 1-6: white, 7-12: black
int board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0; // Initialize board to empty
        }
    }

    // Set up pieces
    board[0][0] = 4; board[0][1] = 3; board[0][2] = 2; board[0][3] = 5; board[0][4] = 6; board[0][5] = 2; board[0][6] = 3; board[0][7] = 4; // RNBQKBNR
    board[1][0] = 1; board[1][1] = 1; board[1][2] = 1; board[1][3] = 1; board[1][4] = 1; board[1][5] = 1; board[1][6] = 1; board[1][7] = 1; // PPPPPPPP
    board[6][0] = 7; board[6][1] = 7; board[6][2] = 7; board[6][3] = 7; board[6][4] = 7; board[6][5] = 7; board[6][6] = 7; board[6][7] = 7; // pppppppp
    board[7][0] = 10; board[7][1] = 9; board[7][2] = 8; board[7][3] = 11; board[7][4] = 12; board[7][5] = 8; board[7][6] = 9; board[7][7] = 10; // rnbqkbnr
}

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%s ", pieceStr[board[i][j]]);
        }
        printf("%d\n", 8 - i);
    }
    printf("  a b c d e f g h\n");
}

int isValidMove(const char* move) {
    if (strlen(move) != 4) return 0; // Move should be 4 characters
    return 1; // Placeholder for validation, always returns valid
}

void makeMove(const char* move) {
    int fromRow = 8 - (move[1] - '0');
    int fromCol = move[0] - 'a';
    int toRow = 8 - (move[3] - '0');
    int toCol = move[2] - 'a';
    
    // Move the piece
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = 0; // Empty the original square
}

int main() {
    char move[5];
    initializeBoard();
    
    printf("Welcome to the Chess Game!\n");
    printBoard();
    
    while (1) {
        printf("Enter your move (e.g., e2e4) or 'exit' to quit: ");
        fgets(move, sizeof(move), stdin);
        move[strcspn(move, "\n")] = 0; // Remove newline
        
        if (strcmp(move, "exit") == 0) {
            printf("Exiting the game.\n");
            break;
        }
        
        if (!isValidMove(move)) {
            printf("Invalid move, please try again.\n");
            continue;
        }
        
        makeMove(move);
        printBoard();
    }
    
    return 0;
}