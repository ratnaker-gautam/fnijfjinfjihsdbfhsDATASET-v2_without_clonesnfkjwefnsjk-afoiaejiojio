//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_ROWS 8
#define BOARD_COLS 8
#define PIECE_TYPES 2
#define SQUARE_SIZE 32

typedef struct {
    char name[10];
    int x, y;
} Piece;

typedef struct {
    Piece player[BOARD_ROWS][BOARD_COLS];
    int player_turn;
} Board;

void init_board(Board *board) {
    int i, j;

    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            board->player[i][j].x = j * SQUARE_SIZE;
            board->player[i][j].y = i * SQUARE_SIZE;
            board->player[i][j].name[0] = 'P';
        }
    }
}

void print_board(const Board *board) {
    int i, j;

    printf("   A B C D E F G H\n");
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            if (board->player[i][j].name[0] == 'P') {
                printf("%c%c", board->player[i][j].name, j < BOARD_COLS - 1 ? " " : "\n");
            } else {
                printf("%c%c", board->player[i][j].name, j < BOARD_COLS - 1 ? " " : "\n");
            }
        }
        printf("\n");
    }
}

void move_piece(Board *board, int piece_x, int piece_y, int dest_x, int dest_y) {
    int i, j;

    if (piece_x < 0 || piece_x >= BOARD_COLS || piece_y < 0 || piece_y >= BOARD_ROWS) {
        printf("Invalid move. Piece not on board.\n");
        return;
    }

    if (board->player[piece_y][piece_x].name[0] == 'P') {
        board->player[dest_y][dest_x].name[0] = board->player[piece_y][piece_x].name[0];
        board->player[dest_y][dest_x].x = dest_x * SQUARE_SIZE;
        board->player[dest_y][dest_x].y = dest_y * SQUARE_SIZE;
        board->player[piece_y][piece_x].name[0] = 'X';
    }
}

void check_win(const Board *board) {
    int i, j;

    if (board->player[0][0].name[0] == 'X') {
        printf("Player 1 wins!\n");
        return;
    }

    if (board->player[BOARD_ROWS - 1][BOARD_COLS - 1].name[0] == 'X') {
        printf("Player 2 wins!\n");
        return;
    }

    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            if (board->player[i][j].name[0] == 'X') {
                if (i == BOARD_ROWS - 1 && j == BOARD_COLS - 1) {
                    printf("Player 2 wins!\n");
                    return;
                }
                if (i == 0 && j == 0) {
                    printf("Player 1 wins!\n");
                    return;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Board board;
    init_board(&board);

    int player_turn = 1;

    while (1) {
        print_board(&board);

        int move = getchar();

        if (move == EOF) {
            break;
        }

        move_piece(&board, move - 'A', move - 'A' + 1, move - 'A' + 2, move - 'A' + 3);

        check_win(&board);

        if (board.player_turn == 2) {
            player_turn = 1;
        } else {
            player_turn = 2;
        }
    }

    return 0;
}