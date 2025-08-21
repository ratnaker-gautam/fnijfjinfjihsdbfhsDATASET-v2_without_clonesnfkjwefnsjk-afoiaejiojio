//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    char piece;
    bool isKing;
} Piece;

typedef struct {
    Piece board[8][8];
    int turn; // 1 for player 1, 2 for player 2
    bool gameOver;
} Game;

void initializeGame(Game *game) {
    // Initialize the board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            game->board[i][j].piece = ' ';
            game->board[i][j].isKing = false;
        }
    }

    // Place the player 1 pieces
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].piece = 'o';
            }
        }
    }

    // Place the player 2 pieces
    for (int i = 5; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].piece = 'x';
            }
        }
    }

    // Set the initial turn to player 1
    game->turn = 1;

    // Set the game over flag to false
    game->gameOver = false;
}

void printBoard(Game *game) {
    // Print the top of the board
    printf("   a b c d e f g h\n");

    // Print the board
    for (int i = 0; i < 8; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < 8; j++) {
            printf("%c ", game->board[i][j].piece);
        }
        printf("\n");
    }
}

bool isValidMove(Game *game, Position start, Position end) {
    // Check if the start and end positions are valid
    if (start.row < 0 || start.row > 7 || start.col < 0 || start.col > 7 ||
        end.row < 0 || end.row > 7 || end.col < 0 || end.col > 7) {
        return false;
    }

    // Check if the start position contains a piece of the current player's color
    if (game->board[start.row][start.col].piece != ('o' + game->turn - 1)) {
        return false;
    }

    // Check if the end position is empty
    if (game->board[end.row][end.col].piece != ' ') {
        return false;
    }

    // Check if the move is a diagonal move
    if (abs(start.row - end.row) != abs(start.col - end.col)) {
        return false;
    }

    // Check if the move is a single move
    if (abs(start.row - end.row) == 1 && abs(start.col - end.col) == 1) {
        return true;
    }

    // Check if the move is a double jump
    if (abs(start.row - end.row) == 2 && abs(start.col - end.col) == 2) {
        int midRow = (start.row + end.row) / 2;
        int midCol = (start.col + end.col) / 2;

        // Check if there is an opponent's piece in the middle position
        if (game->board[midRow][midCol].piece != ('x' + game->turn - 1)) {
            return false;
        }

        return true;
    }

    // The move is not valid
    return false;
}

void makeMove(Game *game, Position start, Position end) {
    // Move the piece from the start position to the end position
    game->board[end.row][end.col] = game->board[start.row][start.col];
    game->board[start.row][start.col].piece = ' ';

    // Check if the piece has become a king
    if (end.row == 0 && game->board[end.row][end.col].piece == 'o') {
        game->board[end.row][end.col].isKing = true;
    } else if (end.row == 7 && game->board[end.row][end.col].piece == 'x') {
        game->board[end.row][end.col].isKing = true;
    }

    // Check if the opponent has any more valid moves
    bool hasValidMoves = false;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (game->board[i][j].piece == ('x' + game->turn - 1) &&
                isValidMove(game, (Position){i, j}, (Position){i + 1, j + 1}) ||
                isValidMove(game, (Position){i, j}, (Position){i + 1, j - 1}) ||
                (game->board[i][j].isKing &&
                 (isValidMove(game, (Position){i, j}, (Position){i - 1, j + 1}) ||
                  isValidMove(game, (Position){i, j}, (Position){i - 1, j - 1})))) {
                hasValidMoves = true;
                break;
            }
        }
    }

    // If the opponent has no more valid moves, the game is over
    if (!hasValidMoves) {
        game->gameOver = true;
    }

    // Switch turns
    game->turn = 3 - game->turn;
}

int main() {
    // Initialize the game
    Game game;
    initializeGame(&game);

    // Print the initial board
    printBoard(&game);

    // Main game loop
    while (!game.gameOver) {
        // Get the player's move
        Position start, end;
        printf("Player %d's turn:\n", game.turn);
        printf("Enter the starting position (e.g. a1): ");
        scanf(" %c%d", &start.col, &start.row);
        start.row = 8 - start.row;
        start.col--;
        printf("Enter the ending position (e.g. b2): ");
        scanf(" %c%d", &end.col, &end.row);
        end.row = 8 - end.row;
        end.col--;

        // Check if the move is valid
        if (!isValidMove(&game, start, end)) {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        makeMove(&game, start, end);

        // Print the updated board
        printBoard(&game);
    }

    // Print the game over message
    printf("Game over! Player %d wins.\n", 3 - game.turn);

    return 0;
}