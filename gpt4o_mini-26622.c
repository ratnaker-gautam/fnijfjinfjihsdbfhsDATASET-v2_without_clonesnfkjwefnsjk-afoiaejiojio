//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 8

typedef enum { EMPTY, WHITE, BLACK } Piece;

typedef struct {
    Piece board[SIZE][SIZE];
} ChessGame;

const char* pieceNames[] = { ".", "W", "B" };

void initGame(ChessGame* game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    game->board[0][0] = game->board[0][7] = WHITE;
    game->board[7][0] = game->board[7][7] = BLACK;
    // Add more pieces if you want - they seem lonely.
}

void printBoard(const ChessGame* game) {
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%s ", pieceNames[game->board[i][j]]);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool isValidMove(ChessGame* game, int fromRow, int fromCol, int toRow, int toCol) {
    // Validate the move, but who am I to judge? No guarantees!
    if (fromRow < 0 || fromRow >= SIZE || fromCol < 0 || fromCol >= SIZE ||
        toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) {
        return false;  // Out of bounds, like my dating life.
    }
    
    if (game->board[fromRow][fromCol] == EMPTY) {
        return false;  // No piece to move - rude!
    }
    
    // Check if the to position is empty or occupied by the opposite color
    if (game->board[toRow][toCol] == EMPTY || 
       (game->board[fromRow][fromCol] == WHITE && game->board[toRow][toCol] == BLACK) ||
       (game->board[fromRow][fromCol] == BLACK && game->board[toRow][toCol] == WHITE)) {
        // Just a casual move. Nothing serious!
        return true;
    }

    return false; // Oops! That was not a valid move.
}

void makeMove(ChessGame* game, int fromRow, int fromCol, int toRow, int toCol) {
    // Because moving pieces is just a part of growing up.
    if (isValidMove(game, fromRow, fromCol, toRow, toCol)) {
        game->board[toRow][toCol] = game->board[fromRow][fromCol];
        game->board[fromRow][fromCol] = EMPTY;
    } else {
        printf("Illegal move! You can't just act like that!\n");
    }
}

int main() {
    ChessGame game;
    initGame(&game);
    
    printf("Welcome to the Crazy Chess! Let’s get this surreal game going!\n");
    
    while (true) {
        printBoard(&game);
        
        char fromColChar, toColChar;
        int fromRow, toRow;

        printf("Enter your move (e.g., e2 e4, or type 'exit' to leave): ");
        
        if (scanf("%d%c %d%c", &fromRow, &fromColChar, &toRow, &toColChar) != 4) {
            char exitCommand[10];
            scanf("%s", exitCommand);
            if (strcmp(exitCommand, "exit") == 0) {
                printf("Thanks for playing! May your future moves be better!\n");
                break;
            } else {
                printf("Invalid input! Are you playing chess or charades?\n");
                continue;
            }
        }
        
        fromColChar -= 'a'; // Transform column from 'a'-'h' to 0-7
        toColChar -= 'a';
        fromRow -= 1; // Transform row from 1-8 to 0-7
        toRow -= 1;

        makeMove(&game, fromRow, fromColChar, toRow, toColChar);
    }
    
    return 0;
}