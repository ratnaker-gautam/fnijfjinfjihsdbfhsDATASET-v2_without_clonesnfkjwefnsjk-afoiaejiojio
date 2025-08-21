//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function declarations
void initializeBoard(ChessBoard *board);
void printBoard(const ChessBoard *board);
int movePiece(ChessBoard *board, const char *move);
int isValidMove(const ChessBoard *board, const char *move);

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    char userMove[5];
    while (1) {
        printBoard(&chessBoard);
        printf("Enter your move (e.g. e2e4): ");
        scanf("%4s", userMove);
        if (strcmp(userMove, "exit") == 0) {
            break;
        }
        if (!movePiece(&chessBoard, userMove)) {
            printf("Invalid move. Try again.\n");
        }
    }
    return 0;
}

void initializeBoard(ChessBoard *board) {
    memset(board, 0, sizeof(ChessBoard));
    // Initialize pawns
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board->board[1][i].type = PAWN;
        board->board[1][i].color = WHITE;
        board->board[6][i].type = PAWN;
        board->board[6][i].color = BLACK;
    }
    // Initialize rooks
    board->board[0][0].type = ROOK; board->board[0][0].color = WHITE;
    board->board[0][7].type = ROOK; board->board[0][7].color = WHITE;
    board->board[7][0].type = ROOK; board->board[7][0].color = BLACK;
    board->board[7][7].type = ROOK; board->board[7][7].color = BLACK;
    // Initialize knights
    board->board[0][1].type = KNIGHT; board->board[0][1].color = WHITE;
    board->board[0][6].type = KNIGHT; board->board[0][6].color = WHITE;
    board->board[7][1].type = KNIGHT; board->board[7][1].color = BLACK;
    board->board[7][6].type = KNIGHT; board->board[7][6].color = BLACK;
    // Initialize bishops
    board->board[0][2].type = BISHOP; board->board[0][2].color = WHITE;
    board->board[0][5].type = BISHOP; board->board[0][5].color = WHITE;
    board->board[7][2].type = BISHOP; board->board[7][2].color = BLACK;
    board->board[7][5].type = BISHOP; board->board[7][5].color = BLACK;
    // Initialize queens
    board->board[0][3].type = QUEEN; board->board[0][3].color = WHITE;
    board->board[7][3].type = QUEEN; board->board[7][3].color = BLACK;
    // Initialize kings
    board->board[0][4].type = KING; board->board[0][4].color = WHITE;
    board->board[7][4].type = KING; board->board[7][4].color = BLACK;
}

void printBoard(const ChessBoard *board) {
    for (int i = BOARD_SIZE - 1; i >= 0; --i) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board->board[i][j].type == EMPTY) {
                printf(". ");
            } else {
                char pieceChar = ' ';
                switch (board->board[i][j].type) {
                    case PAWN:   pieceChar = 'P'; break;
                    case KNIGHT: pieceChar = 'N'; break;
                    case BISHOP: pieceChar = 'B'; break;
                    case ROOK:   pieceChar = 'R'; break;
                    case QUEEN:  pieceChar = 'Q'; break;
                    case KING:   pieceChar = 'K'; break;
                }
                if (board->board[i][j].color == BLACK) {
                    pieceChar += 32; // Make lowercase
                }
                printf("%c ", pieceChar);
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

int movePiece(ChessBoard *board, const char *move) {
    if (!isValidMove(board, move)) return 0;
    // Extract positions
    int startCol = move[0] - 'a';
    int startRow = move[1] - '1';
    int endCol = move[2] - 'a';
    int endRow = move[3] - '1';

    board->board[endRow][endCol] = board->board[startRow][startCol];
    board->board[startRow][startCol].type = EMPTY;

    return 1;
}

int isValidMove(const ChessBoard *board, const char *move) {
    // Check the format (e.g., e2e4)
    if (strlen(move) != 4) return 0;
    
    int startCol = move[0] - 'a';
    int startRow = move[1] - '1';
    int endCol = move[2] - 'a';
    int endRow = move[3] - '1';

    // Check bounds
    if (startCol < 0 || startCol >= BOARD_SIZE || startRow < 0 || startRow >= BOARD_SIZE ||
        endCol < 0 || endCol >= BOARD_SIZE || endRow < 0 || endRow >= BOARD_SIZE) {
        return 0;
    }

    // Check if there is a piece to move
    if (board->board[startRow][startCol].type == EMPTY) return 0;

    return 1;
}