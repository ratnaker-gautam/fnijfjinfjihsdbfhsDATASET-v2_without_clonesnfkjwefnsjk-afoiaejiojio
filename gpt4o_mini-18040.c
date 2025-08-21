//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

// Define the pieces
typedef enum {
    EMPTY = 0, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} Piece;

// Define the colors
typedef enum {
    NONE = 0, WHITE, BLACK
} Color;

// Structure to represent a square on the board
typedef struct {
    Piece piece;
    Color color;
} Square;

// Structure to represent the entire game board
typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
    Color currentTurn;
} GameState;

// Function declarations
void initializeBoard(GameState *game);
void printBoard(const GameState *game);
int evaluateBoard(const GameState *game);
Color switchColor(Color color);
int isMoveValid(const GameState *game, int startX, int startY, int endX, int endY);
void aiMove(GameState *game);
void makeMove(GameState *game, int startX, int startY, int endX, int endY);

// Initialize the board with pieces in their starting positions
void initializeBoard(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].piece = EMPTY;
            game->board[i][j].color = NONE;
        }
    }

    // Place Pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i].piece = PAWN;     // White pawns
        game->board[1][i].color = WHITE;

        game->board[6][i].piece = PAWN;     // Black pawns
        game->board[6][i].color = BLACK;
    }

    // Place other Pieces
    Piece pieces[] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[0][i].piece = pieces[i]; // White pieces
        game->board[0][i].color = WHITE;

        game->board[7][i].piece = pieces[i]; // Black pieces
        game->board[7][i].color = BLACK;
    }

    game->currentTurn = WHITE; // White starts first
}

// Function to print the board in a console
void printBoard(const GameState *game) {
    const char *pieceSymbols[] = {" ", "P", "N", "B", "R", "Q", "K"};
    const char *colorSymbols[] = {"", "W", "B"};

    printf("\n  a  b  c  d  e  f  g  h\n");
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            Square square = game->board[i][j];
            if (square.piece != EMPTY) {
                printf("[%s%s]", colorSymbols[square.color], pieceSymbols[square.piece]);
            } else {
                printf("[ ]");
            }
        }
        printf("\n");
    }
}

// Evaluate board for a simplistic heuristic
int evaluateBoard(const GameState *game) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Square square = game->board[i][j];
            switch (square.piece) {
                case PAWN: score += (square.color == WHITE) ? 1 : -1; break;
                case KNIGHT: score += (square.color == WHITE) ? 3 : -3; break;
                case BISHOP: score += (square.color == WHITE) ? 3 : -3; break;
                case ROOK: score += (square.color == WHITE) ? 5 : -5; break;
                case QUEEN: score += (square.color == WHITE) ? 9 : -9; break;
                case KING: score += (square.color == WHITE) ? 10 : -10; break;
                default: break;
            }
        }
    }
    return score;
}

// Switching turns
Color switchColor(Color color) {
    return (color == WHITE) ? BLACK : WHITE;
}

// Check if the move is valid (basic form)
int isMoveValid(const GameState *game, int startX, int startY, int endX, int endY) {
    Square startSquare = game->board[startY][startX];
    Square endSquare = game->board[endY][endX];

    // Check if the start contains the player's own piece
    if (startSquare.color != game->currentTurn) {
        return 0;
    }

    // Check for capturing the same color
    if (endSquare.color == game->currentTurn) {
        return 0;
    }

    // For this example, allow movement to any empty square or capture only
    return 1;
}

// AI Makes its move using random available moves
void aiMove(GameState *game) {
    srand(time(NULL));
    int startX, startY, endX, endY;
    int moveMade = 0;

    while (!moveMade) {
        startX = rand() % BOARD_SIZE;
        startY = rand() % BOARD_SIZE;
        endX = rand() % BOARD_SIZE;
        endY = rand() % BOARD_SIZE;

        if (isMoveValid(game, startX, startY, endX, endY)) {
            makeMove(game, startX, startY, endX, endY);
            moveMade = 1;
        }
    }
}

// Update the game state by making the move
void makeMove(GameState *game, int startX, int startY, int endX, int endY) {
    game->board[endY][endX] = game->board[startY][startX];
    game->board[startY][startX].piece = EMPTY;
    game->board[startY][startX].color = NONE;

    game->currentTurn = switchColor(game->currentTurn);
}

int main() {
    GameState game;
    initializeBoard(&game);
    printBoard(&game);

    int turnCount = 0;
    while (turnCount < 100) {
        if (game.currentTurn == WHITE) {
            int startX, startY, endX, endY;
            printf("\nWhite's turn. Enter your move (e.g., e2 e4): ");
            char input[6];
            fgets(input, sizeof(input), stdin);

            // Convert moves
            startX = input[0] - 'a';
            startY = input[1] - '1';
            endX = input[3] - 'a';
            endY = input[4] - '1';

            if (isMoveValid(&game, startX, startY, endX, endY)) {
                makeMove(&game, startX, startY, endX, endY);
            } else {
                printf("Invalid move! Try again.\n");
                continue;
            }
        } else {
            aiMove(&game);
        }

        printBoard(&game);
        turnCount++;
    }

    return 0;
}