//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NUM_PIECES 12
#define NUM_JUMPERS 2

enum piece_color { BLACK, WHITE };
enum piece_type { PAWN, JUMPER };

struct piece {
    enum piece_color color;
    enum piece_type type;
};

void init_board(struct piece board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].color = BLACK;
            board[i][j].type = PAWN;
        }
    }

    board[0][0].color = WHITE;
    board[0][0].type = JUMPER;
    board[7][0].color = WHITE;
    board[7][0].type = JUMPER;
}

void print_board(struct piece board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf(" %c ", (board[i][j].color == BLACK)? 'B' : 'W');
        }
        printf("\n");
    }
}

int is_valid_move(struct piece board[BOARD_SIZE][BOARD_SIZE], int from_row, int from_col, int to_row, int to_col) {
    int dx = to_col - from_col;
    int dy = to_row - from_row;

    if (dx == 0 && dy == 1 && board[to_row][to_col].type == PAWN) {
        return 1;
    } else if (dx == 0 && dy == -1 && board[to_row][to_col].type == JUMPER) {
        return 1;
    } else if (dx == 1 && dy == 0 && board[to_row][to_col].type == JUMPER) {
        return 1;
    } else if (dx == -1 && dy == 0 && board[to_row][to_col].type == JUMPER) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    struct piece board[BOARD_SIZE][BOARD_SIZE];
    init_board(board);

    int current_player = BLACK;
    int selected_row, selected_col;

    while (1) {
        system("clear");
        print_board(board);

        int valid_move = 0;

        do {
            printf("Player %c's turn.\n", (current_player == BLACK)? 'B' : 'W');
            printf("Select a piece to move: ");
            scanf("%d %d", &selected_row, &selected_col);

            if (is_valid_move(board, selected_row, selected_col, selected_row, selected_col)) {
                valid_move = 1;
            }
        } while (!valid_move);

        board[selected_row][selected_col].color = current_player;

        if (current_player == BLACK) {
            current_player = WHITE;
        } else {
            current_player = BLACK;
        }
    }

    return 0;
}