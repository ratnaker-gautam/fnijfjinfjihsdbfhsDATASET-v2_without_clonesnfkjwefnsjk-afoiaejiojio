//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 8
#define MAX_MOVES 128

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
    Color turn;
} GameState;

void initialize_board(GameState *game) {
    // Initialize empty squares
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].piece = EMPTY;
            game->board[i][j].color = WHITE; // Color is irrelevant for empty squares
        }
    }
    
    // Set up pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i].piece = PAWN;
        game->board[1][i].color = BLACK;
        game->board[6][i].piece = PAWN;
        game->board[6][i].color = WHITE;
    }

    // Set up rooks
    game->board[0][0].piece = ROOK; game->board[0][0].color = BLACK;
    game->board[0][7].piece = ROOK; game->board[0][7].color = BLACK;
    game->board[7][0].piece = ROOK; game->board[7][0].color = WHITE;
    game->board[7][7].piece = ROOK; game->board[7][7].color = WHITE;

    // Set up knights
    game->board[0][1].piece = KNIGHT; game->board[0][1].color = BLACK;
    game->board[0][6].piece = KNIGHT; game->board[0][6].color = BLACK;
    game->board[7][1].piece = KNIGHT; game->board[7][1].color = WHITE;
    game->board[7][6].piece = KNIGHT; game->board[7][6].color = WHITE;

    // Set up bishops
    game->board[0][2].piece = BISHOP; game->board[0][2].color = BLACK;
    game->board[0][5].piece = BISHOP; game->board[0][5].color = BLACK;
    game->board[7][2].piece = BISHOP; game->board[7][2].color = WHITE;
    game->board[7][5].piece = BISHOP; game->board[7][5].color = WHITE;

    // Set up queens and kings
    game->board[0][3].piece = QUEEN; game->board[0][3].color = BLACK;
    game->board[0][4].piece = KING; game->board[0][4].color = BLACK;
    game->board[7][3].piece = QUEEN; game->board[7][3].color = WHITE;
    game->board[7][4].piece = KING; game->board[7][4].color = WHITE;

    game->turn = WHITE; // White starts
}

void print_board(const GameState *game) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j].piece) {
                case EMPTY: printf(". "); break;
                case PAWN: printf("%c ", game->board[i][j].color == WHITE ? 'P' : 'p'); break;
                case KNIGHT: printf("%c ", game->board[i][j].color == WHITE ? 'N' : 'n'); break;
                case BISHOP: printf("%c ", game->board[i][j].color == WHITE ? 'B' : 'b'); break;
                case ROOK: printf("%c ", game->board[i][j].color == WHITE ? 'R' : 'r'); break;
                case QUEEN: printf("%c ", game->board[i][j].color == WHITE ? 'Q' : 'q'); break;
                case KING: printf("%c ", game->board[i][j].color == WHITE ? 'K' : 'k'); break;
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool is_valid_move(const GameState *game, int startX, int startY, int endX, int endY) {
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return false; // Out of bounds
    }
    if (game->board[startX][startY].color != game->turn) {
        return false; // Not this player's turn
    }
    if (game->board[endX][endY].color == game->turn) {
        return false; // Can't capture your own piece
    }
    // Implement basic movement rules (for now only pawns)
    if (game->board[startX][startY].piece == PAWN) {
        if (game->turn == WHITE) {
            if (startX + 1 == endX && startY == endY && game->board[endX][endY].piece == EMPTY) {
                return true; // Move forward
            }
            if (startX + 1 == endX && (startY - 1 == endY || startY + 1 == endY) &&
                game->board[endX][endY].piece != EMPTY) {
                return true; // Capture diagonally
            }
        } else { // BLACK
            if (startX - 1 == endX && startY == endY && game->board[endX][endY].piece == EMPTY) {
                return true; // Move forward
            }
            if (startX - 1 == endX && (startY - 1 == endY || startY + 1 == endY) &&
                game->board[endX][endY].piece != EMPTY) {
                return true; // Capture diagonally
            }
        }
    }
    // Additional piece movement logic would be added here.
    return false; // Invalid move
}

void make_move(GameState *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY]; // Move-piece
    game->board[startX][startY].piece = EMPTY; // Empty start square
    game->turn = (game->turn == WHITE) ? BLACK : WHITE; // Switch turn
}

int main() {
    GameState game;
    initialize_board(&game);
    print_board(&game);

    while (true) {
        char input[10];
        printf("%s's turn. Enter move (e.g., e2 e4): ", (game.turn == WHITE ? "White" : "Black"));
        fgets(input, sizeof(input), stdin);
        
        int startX = 8 - (input[1] - '0');
        int startY = input[0] - 'a';
        int endX = 8 - (input[4] - '0');
        int endY = input[3] - 'a';

        if (is_valid_move(&game, startX, startY, endX, endY)) {
            make_move(&game, startX, startY, endX, endY);
            print_board(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}