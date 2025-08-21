//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE 2

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int player;
    Position position;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void initialize_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].player = 0;
            board->board[i][j].position.row = i;
            board->board[i][j].position.col = j;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board->board[i][j].player = BLACK;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board->board[i][j].player = WHITE;
            }
        }
    }
}

void print_board(Board *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->board[i][j].player) {
                case BLACK:
                    printf("B ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
                default:
                    printf("  ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(Board *board, Piece *piece, Position *new_position) {
    if (new_position->row < 0 || new_position->row >= BOARD_SIZE || new_position->col < 0 || new_position->col >= BOARD_SIZE) {
        return 0;
    }

    if (board->board[new_position->row][new_position->col].player != 0) {
        return 0;
    }

    if (piece->player == BLACK) {
        if (new_position->row - piece->position.row != -1) {
            return 0;
        }
    } else if (piece->player == WHITE) {
        if (new_position->row - piece->position.row != 1) {
            return 0;
        }
    }

    if (abs(new_position->col - piece->position.col) != 1) {
        return 0;
    }

    return 1;
}

int is_capture_move(Board *board, Piece *piece, Position *new_position) {
    if (!is_valid_move(board, piece, new_position)) {
        return 0;
    }

    int opponent_player = piece->player == BLACK ? WHITE : BLACK;

    if (board->board[new_position->row][new_position->col + 1].player == opponent_player && board->board[new_position->row][new_position->col + 1].position.col == new_position->col + 1) {
        return 1;
    }

    if (board->board[new_position->row][new_position->col - 1].player == opponent_player && board->board[new_position->row][new_position->col - 1].position.col == new_position->col - 1) {
        return 1;
    }

    return 0;
}

void make_move(Board *board, Piece *piece, Position *new_position) {
    if (!is_valid_move(board, piece, new_position)) {
        return;
    }

    if (is_capture_move(board, piece, new_position)) {
        int opponent_player = piece->player == BLACK ? WHITE : BLACK;

        if (board->board[new_position->row][new_position->col + 1].player == opponent_player && board->board[new_position->row][new_position->col + 1].position.col == new_position->col + 1) {
            board->board[new_position->row][new_position->col + 1].player = 0;
        }

        if (board->board[new_position->row][new_position->col - 1].player == opponent_player && board->board[new_position->row][new_position->col - 1].position.col == new_position->col - 1) {
            board->board[new_position->row][new_position->col - 1].player = 0;
        }
    }

    piece->position.row = new_position->row;
    piece->position.col = new_position->col;
    board->board[new_position->row][new_position->col] = *piece;
    board->board[piece->position.row][piece->position.col].player = 0;
}

int is_game_over(Board *board) {
    int black_pieces = 0;
    int white_pieces = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j].player == BLACK) {
                black_pieces++;
            } else if (board->board[i][j].player == WHITE) {
                white_pieces++;
            }
        }
    }

    if (black_pieces == 0 || white_pieces == 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Board board;
    initialize_board(&board);

    int player = BLACK;

    while (!is_game_over(&board)) {
        print_board(&board);

        printf("Player %d's turn\n", player);

        int row, col;
        printf("Enter the row and column of the piece you want to move: ");
        scanf("%d %d", &row, &col);

        Piece *piece = &board.board[row][col];

        if (piece->player != player) {
            printf("Invalid piece selected\n");
            continue;
        }

        printf("Enter the row and column of the square you want to move to: ");
        scanf("%d %d", &row, &col);

        Position new_position = { row, col };

        if (!is_valid_move(&board, piece, &new_position)) {
            printf("Invalid move\n");
            continue;
        }

        make_move(&board, piece, &new_position);

        player = player == BLACK ? WHITE : BLACK;
    }

    print_board(&board);

    if (player == BLACK) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}