//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING
} PieceType;

typedef struct {
    PieceType type;
    int color; // 0 for black, 1 for white
} Piece;

typedef struct {
    Piece* board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function prototypes
void init_board(ChessBoard* board);
void print_board(ChessBoard* board);
int make_move(ChessBoard* board, const char* move);
char* convert_coords(int x, int y);
void free_board(ChessBoard* board);

int main() {
    ChessBoard board;
    init_board(&board);
    char move[5];

    printf("Welcome to Simple C Chess!\n");
    while (1) {
        print_board(&board);
        printf("Enter your move (e.g., e2e4) or 'quit' to exit: ");
        scanf("%s", move);

        if (strcmp(move, "quit") == 0) break;

        if (make_move(&board, move)) {
            printf("Move made: %s\n", move);
        } else {
            printf("Invalid move!\n");
        }
    }

    free_board(&board);
    return 0;
}

void init_board(ChessBoard* board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j] = NULL;
        }
    }

    // Initial setup for pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[1][i] = malloc(sizeof(Piece));
        board->board[1][i]->type = PAWN;
        board->board[1][i]->color = 0; // Black

        board->board[6][i] = malloc(sizeof(Piece));
        board->board[6][i]->type = PAWN;
        board->board[6][i]->color = 1; // White
    }

    // Initial setup for rooks, knights, bishops, queens, kings
    PieceType pieceTypes[] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[0][i] = malloc(sizeof(Piece));
        board->board[0][i]->type = pieceTypes[i];
        board->board[0][i]->color = 0; // Black

        board->board[7][i] = malloc(sizeof(Piece));
        board->board[7][i]->type = pieceTypes[i];
        board->board[7][i]->color = 1; // White
    }
}

void print_board(ChessBoard* board) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j] == NULL) {
                printf(". ");
            } else {
                char pieceChar;
                switch (board->board[i][j]->type) {
                    case PAWN: pieceChar = 'P'; break;
                    case ROOK: pieceChar = 'R'; break;
                    case KNIGHT: pieceChar = 'N'; break;
                    case BISHOP: pieceChar = 'B'; break;
                    case QUEEN: pieceChar = 'Q'; break;
                    case KING: pieceChar = 'K'; break;
                    default: pieceChar = '.'; break;
                }
                printf("%c%c ", board->board[i][j]->color ? pieceChar : tolower(pieceChar));
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

int make_move(ChessBoard* board, const char* move) {
    if (strlen(move) != 4) return 0;

    int fromX = move[0] - 'a';
    int fromY = move[1] - '1';
    int toX = move[2] - 'a';
    int toY = move[3] - '1';

    if (fromX < 0 || fromX >= BOARD_SIZE || fromY < 0 || fromY >= BOARD_SIZE ||
        toX < 0 || toX >= BOARD_SIZE || toY < 0 || toY >= BOARD_SIZE) {
        return 0; // Invalid coordinates
    }

    Piece* piece = board->board[fromY][fromX];
    if (piece == NULL) return 0; // No piece to move

    // Move the piece
    board->board[toY][toX] = piece;
    board->board[fromY][fromX] = NULL;

    return 1; // Move successful
}

void free_board(ChessBoard* board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            free(board->board[i][j]);
        }
    }
}