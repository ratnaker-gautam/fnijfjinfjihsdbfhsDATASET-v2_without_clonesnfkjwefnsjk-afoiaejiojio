//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 2048

typedef enum {
    EMPTY,
    WHITE_PAWN,
    BLACK_PAWN,
    WHITE_ROOK,
    BLACK_ROOK,
    WHITE_KNIGHT,
    BLACK_KNIGHT,
    WHITE_BISHOP,
    BLACK_BISHOP,
    WHITE_QUEEN,
    BLACK_QUEEN,
    WHITE_KING,
    BLACK_KING
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initialize_board(ChessBoard *chessBoard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessBoard->board[i][j] = EMPTY;
        }
    }
    
    // Set up pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i] = WHITE_PAWN;
        chessBoard->board[6][i] = BLACK_PAWN;
    }

    // Set up rooks
    chessBoard->board[0][0] = WHITE_ROOK; chessBoard->board[0][7] = WHITE_ROOK;
    chessBoard->board[7][0] = BLACK_ROOK; chessBoard->board[7][7] = BLACK_ROOK;
    
    // Set up knights
    chessBoard->board[0][1] = WHITE_KNIGHT; chessBoard->board[0][6] = WHITE_KNIGHT;
    chessBoard->board[7][1] = BLACK_KNIGHT; chessBoard->board[7][6] = BLACK_KNIGHT;
    
    // Set up bishops
    chessBoard->board[0][2] = WHITE_BISHOP; chessBoard->board[0][5] = WHITE_BISHOP;
    chessBoard->board[7][2] = BLACK_BISHOP; chessBoard->board[7][5] = BLACK_BISHOP;
    
    // Set up queens
    chessBoard->board[0][3] = WHITE_QUEEN;
    chessBoard->board[7][3] = BLACK_QUEEN;
    
    // Set up kings
    chessBoard->board[0][4] = WHITE_KING;
    chessBoard->board[7][4] = BLACK_KING;
}

void print_board(const ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            char pieceChar = ' ';
            switch(chessBoard->board[i][j]) {
                case WHITE_PAWN: pieceChar = 'P'; break;
                case BLACK_PAWN: pieceChar = 'p'; break;
                case WHITE_ROOK: pieceChar = 'R'; break;
                case BLACK_ROOK: pieceChar = 'r'; break;
                case WHITE_KNIGHT: pieceChar = 'N'; break;
                case BLACK_KNIGHT: pieceChar = 'n'; break;
                case WHITE_BISHOP: pieceChar = 'B'; break;
                case BLACK_BISHOP: pieceChar = 'b'; break;
                case WHITE_QUEEN: pieceChar = 'Q'; break;
                case BLACK_QUEEN: pieceChar = 'q'; break;
                case WHITE_KING: pieceChar = 'K'; break;
                case BLACK_KING: pieceChar = 'k'; break;
                default: break;
            }
            printf("%c ", pieceChar);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

bool move_piece(ChessBoard *chessBoard, const char *move) {
    int from_x = 8 - (move[1] - '0');
    int from_y = move[0] - 'a';
    int to_x = 8 - (move[3] - '0');
    int to_y = move[2] - 'a';
    
    if (from_x < 0 || from_x >= BOARD_SIZE || from_y < 0 || from_y >= BOARD_SIZE ||
        to_x < 0 || to_x >= BOARD_SIZE || to_y < 0 || to_y >= BOARD_SIZE) {
        printf("Invalid move: out of bounds!\n");
        return false;
    }

    Piece piece_to_move = chessBoard->board[from_x][from_y];
    
    if (piece_to_move == EMPTY) {
        printf("Invalid move: no piece at source!\n");
        return false;
    }

    // Move the piece
    chessBoard->board[to_x][to_y] = piece_to_move;
    chessBoard->board[from_x][from_y] = EMPTY;

    printf("Moved piece from %c%c to %c%c!\n", move[0], move[1], move[2], move[3]);
    return true;
}

int main() {
    ChessBoard chessBoard;
    initialize_board(&chessBoard);
    char move[5];

    printf("Welcome to the C Chess Engine!\n");
    print_board(&chessBoard);
    
    while (true) {
        printf("Enter your move (e.g., e2 e4 or 'exit' to quit): ");
        scanf("%s", move);
        
        if (strcmp(move, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        }

        if (strlen(move) != 5 || move[2] != ' ') {
            printf("Invalid input format! Please enter moves like 'e2 e4'.\n");
            continue;
        }

        // Convert the input into a move command
        char formatted_move[5];
        snprintf(formatted_move, sizeof(formatted_move), "%c%c%c%c", 
                 move[0], move[1], move[3], move[4]);
        
        move_piece(&chessBoard, formatted_move);
        print_board(&chessBoard);
    }

    return 0;
}