//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Move;

typedef struct {
    char piece;
    int color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} Board;

void print_board(Board* board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = board->board[i][j];
            if (piece.piece == ' ') {
                printf("  ");
            } else {
                printf("%c%c", piece.color == 0 ? 'W' : 'B', piece.piece);
            }
        }
        printf("\n");
    }
}

int is_valid_move(Board* board, Move* move) {
    Piece piece = board->board[move->y][move->x];
    if (piece.piece == ' ') {
        return 0;
    }
    if (piece.color == board->turn) {
        return 0;
    }
    return 1;
}

void make_move(Board* board, Move* move) {
    Piece piece = board->board[move->y][move->x];
    board->board[move->y][move->x] = board->board[move->y][move->x];
    board->board[move->y][move->x] = piece;
    board->turn = (board->turn + 1) % 2;
}

int is_checkmate(Board* board) {
    int king_x, king_y;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = board->board[i][j];
            if (piece.piece == 'K' && piece.color == board->turn) {
                king_x = j;
                king_y = i;
                break;
            }
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = board->board[i][j];
            if (piece.color != board->turn && is_valid_move(board, &(Move){j, i})) {
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    Board board;
    memset(&board, 0, sizeof(Board));

    board.board[0][0] = (Piece){'R', 0};
    board.board[0][1] = (Piece){'N', 0};
    board.board[0][2] = (Piece){'B', 0};
    board.board[0][3] = (Piece){'Q', 0};
    board.board[0][4] = (Piece){'K', 0};
    board.board[0][5] = (Piece){'B', 0};
    board.board[0][6] = (Piece){'N', 0};
    board.board[0][7] = (Piece){'R', 0};

    board.board[1][0] = (Piece){'P', 0};
    board.board[1][1] = (Piece){'P', 0};
    board.board[1][2] = (Piece){'P', 0};
    board.board[1][3] = (Piece){'P', 0};
    board.board[1][4] = (Piece){'P', 0};
    board.board[1][5] = (Piece){'P', 0};
    board.board[1][6] = (Piece){'P', 0};
    board.board[1][7] = (Piece){'P', 0};

    board.board[7][0] = (Piece){'R', 1};
    board.board[7][1] = (Piece){'N', 1};
    board.board[7][2] = (Piece){'B', 1};
    board.board[7][3] = (Piece){'Q', 1};
    board.board[7][4] = (Piece){'K', 1};
    board.board[7][5] = (Piece){'B', 1};
    board.board[7][6] = (Piece){'N', 1};
    board.board[7][7] = (Piece){'R', 1};

    board.board[6][0] = (Piece){'P', 1};
    board.board[6][1] = (Piece){'P', 1};
    board.board[6][2] = (Piece){'P', 1};
    board.board[6][3] = (Piece){'P', 1};
    board.board[6][4] = (Piece){'P', 1};
    board.board[6][5] = (Piece){'P', 1};
    board.board[6][6] = (Piece){'P', 1};
    board.board[6][7] = (Piece){'P', 1};

    board.turn = 0;

    while (!is_checkmate(&board)) {
        print_board(&board);

        Move move;
        printf("Enter your move: ");
        scanf("%d %d", &move.x, &move.y);

        if (is_valid_move(&board, &move)) {
            make_move(&board, &move);
        } else {
            printf("Invalid move.\n");
        }
    }

    print_board(&board);
    printf("Checkmate! %s wins.\n", board.turn == 0 ? "White" : "Black");

    return 0;
}