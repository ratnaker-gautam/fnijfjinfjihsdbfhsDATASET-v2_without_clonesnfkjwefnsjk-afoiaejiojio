//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdbool.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessboard) {
    const char *initial = 
        "rnbqkbnr"
        "pppppppp"
        "........"
        "........"
        "........"
        "........"
        "PPPPPPPP"
        "RNBQKBNR";
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            chessboard->board[i][j] = initial[i * SIZE + j];
        }
    }
}

void displayBoard(const ChessBoard *chessboard) {
    printf("\n   a b c d e f g h\n");
    printf("  -----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d| ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", chessboard->board[i][j]);
        }
        printf("|\n");
    }
    printf("  -----------------\n\n");
}

bool isValidMove(char piece, int srcRow, int srcCol, int destRow, int destCol) {
    // Add rules for each piece here (not fully implemented for simplicity)
    // For now, just basic checks
    if (srcRow < 0 || srcRow >= SIZE || destRow < 0 || destRow >= SIZE ||
        srcCol < 0 || srcCol >= SIZE || destCol < 0 || destCol >= SIZE) return false;

    // You can implement specific piece movements logic here (e.g., rooks, knights)
    return true;
}

void makeMove(ChessBoard *chessboard, int srcRow, int srcCol, int destRow, int destCol) {
    // Assuming isValidMove is already checked
    chessboard->board[destRow][destCol] = chessboard->board[srcRow][srcCol];
    chessboard->board[srcRow][srcCol] = '.';
}

void simpleMoveAI(ChessBoard *chessboard) {
    // Simple logic to move a pawn forward (just for demonstration)
    for (int col = 0; col < SIZE; col++) {
        if (chessboard->board[6][col] == 'P') { // Check for pawns
            if (chessboard->board[5][col] == '.') {
                makeMove(chessboard, 6, col, 5, col);
                break; // Only make one move for simplicity
            }
        }
    }
}

int main() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);
    displayBoard(&chessboard);

    while (true) {
        // Simple turn-based logic
        printf("Sherlock Holmes is pondering a move...\n");
        simpleMoveAI(&chessboard);
        displayBoard(&chessboard);

        // Exit condition for the sake of this example
        // You can implement more complex logic as needed
        char choice;
        printf("Would you like to continue? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'n' || choice == 'N') break;
    }

    printf("Thank you for playing! Until next time...\n");
    return 0;
}