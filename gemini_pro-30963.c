//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 200

typedef enum {
    BLACK,
    WHITE
} Color;

typedef enum {
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
} Piece;

typedef struct {
    Color color;
    Piece piece;
    int x;
    int y;
} BoardPosition;

typedef struct {
    BoardPosition board[BOARD_SIZE][BOARD_SIZE];
    Color turn;
} ChessBoard;

void print_board(ChessBoard *board) {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            BoardPosition position = board->board[x][y];
            char piece = '-';
            if (position.piece != 0) {
                switch (position.piece) {
                    case PAWN:
                        piece = 'P';
                        break;
                    case KNIGHT:
                        piece = 'N';
                        break;
                    case BISHOP:
                        piece = 'B';
                        break;
                    case ROOK:
                        piece = 'R';
                        break;
                    case QUEEN:
                        piece = 'Q';
                        break;
                    case KING:
                        piece = 'K';
                        break;
                }
                if (position.color == BLACK) {
                    piece += 32;
                }
            }
            printf("%c ", piece);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    // Initialize the chess board
    ChessBoard board;
    board.turn = WHITE;
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            board.board[x][y].color = 0;
            board.board[x][y].piece = 0;
            board.board[x][y].x = x;
            board.board[x][y].y = y;
        }
    }

    // Place the initial pieces on the board
    for (int x = 0; x < BOARD_SIZE; x++) {
        board.board[x][1].color = BLACK;
        board.board[x][1].piece = PAWN;
        board.board[x][6].color = WHITE;
        board.board[x][6].piece = PAWN;
    }

    for (int x = 0; x < BOARD_SIZE; x++) {
        board.board[0][x].color = BLACK;
        board.board[7][x].color = WHITE;
    }
    board.board[0][0].piece = ROOK;
    board.board[0][1].piece = KNIGHT;
    board.board[0][2].piece = BISHOP;
    board.board[0][3].piece = QUEEN;
    board.board[0][4].piece = KING;
    board.board[0][5].piece = BISHOP;
    board.board[0][6].piece = KNIGHT;
    board.board[0][7].piece = ROOK;

    board.board[7][0].piece = ROOK;
    board.board[7][1].piece = KNIGHT;
    board.board[7][2].piece = BISHOP;
    board.board[7][3].piece = QUEEN;
    board.board[7][4].piece = KING;
    board.board[7][5].piece = BISHOP;
    board.board[7][6].piece = KNIGHT;
    board.board[7][7].piece = ROOK;

    // Print the initial board
    print_board(&board);

    // Get the player's move
    char move[5];
    while (1) {
        printf("Enter your move (e.g. e2e4): ");
        scanf("%s", move);

        // Parse the move
        int from_x = move[0] - 'a';
        int from_y = move[1] - '1';
        int to_x = move[2] - 'a';
        int to_y = move[3] - '1';

        // Check if the move is valid
        if (from_x < 0 || from_x >= BOARD_SIZE || from_y < 0 || from_y >= BOARD_SIZE ||
            to_x < 0 || to_x >= BOARD_SIZE || to_y < 0 || to_y >= BOARD_SIZE) {
            printf("Invalid move.\n");
            continue;
        }

        BoardPosition from = board.board[from_x][from_y];
        BoardPosition to = board.board[to_x][to_y];

        if (from.color != board.turn || from.piece == 0) {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        board.board[to_x][to_y] = from;
        board.board[from_x][from_y].color = 0;
        board.board[from_x][from_y].piece = 0;

        // Switch turns
        board.turn = board.turn == WHITE ? BLACK : WHITE;

        // Print the updated board
        print_board(&board);
    }

    return 0;
}