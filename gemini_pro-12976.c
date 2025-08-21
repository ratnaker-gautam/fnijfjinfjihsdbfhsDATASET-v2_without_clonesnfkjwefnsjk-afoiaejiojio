//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define WHITE 1
#define BLACK 2

typedef struct {
    int row;
    int col;
} Move;

int board[BOARD_SIZE][BOARD_SIZE];
int current_player;

void init_board() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board[row][col] = EMPTY;
        }
    }

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if ((row + col) % 2 == 0) {
                board[row][col] = BLACK;
            }
        }
    }

    for (int row = BOARD_SIZE - 3; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if ((row + col) % 2 == 0) {
                board[row][col] = WHITE;
            }
        }
    }
}

void print_board() {
    printf("   ");
    for (int col = 0; col < BOARD_SIZE; col++) {
        printf("%d ", col);
    }
    printf("\n");

    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            switch (board[row][col]) {
                case EMPTY:
                    printf("  ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
            }
        }
        printf("\n");
    }
}

int valid_move(Move move) {
    if (move.row < 0 || move.row >= BOARD_SIZE) {
        return 0;
    }

    if (move.col < 0 || move.col >= BOARD_SIZE) {
        return 0;
    }

    if (board[move.row][move.col] != EMPTY) {
        return 0;
    }

    return 1;
}

int make_move(Move move) {
    if (!valid_move(move)) {
        return 0;
    }

    board[move.row][move.col] = current_player;

    int captured = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            int row = move.row + i;
            int col = move.col + j;

            if (row < 0 || row >= BOARD_SIZE) {
                continue;
            }

            if (col < 0 || col >= BOARD_SIZE) {
                continue;
            }

            if (board[row][col] == 3 - current_player) {
                int jump_row = row + i;
                int jump_col = col + j;

                if (jump_row < 0 || jump_row >= BOARD_SIZE) {
                    continue;
                }

                if (jump_col < 0 || jump_col >= BOARD_SIZE) {
                    continue;
                }

                if (board[jump_row][jump_col] == EMPTY) {
                    board[row][col] = EMPTY;
                    board[jump_row][jump_col] = current_player;
                    captured++;
                }
            }
        }
    }

    return captured;
}

int get_winner() {
    int white_count = 0;
    int black_count = 0;

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == WHITE) {
                white_count++;
            } else if (board[row][col] == BLACK) {
                black_count++;
            }
        }
    }

    if (white_count == 0) {
        return BLACK;
    }

    if (black_count == 0) {
        return WHITE;
    }

    return EMPTY;
}

int main() {
    init_board();

    current_player = WHITE;

    while (1) {
        print_board();

        printf("Player %d's turn:\n", current_player);

        int row, col;
        printf("Enter row: ");
        scanf("%d", &row);
        printf("Enter column: ");
        scanf("%d", &col);

        Move move = {row, col};

        int captured = make_move(move);

        if (captured > 0) {
            // Allow player to continue playing if they captured a piece
            continue;
        }

        int winner = get_winner();

        if (winner != EMPTY) {
            print_board();

            if (winner == WHITE) {
                printf("White wins!\n");
            } else if (winner == BLACK) {
                printf("Black wins!\n");
            }

            break;
        }

        // Switch players
        current_player = 3 - current_player;
    }

    return 0;
}