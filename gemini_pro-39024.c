//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE 2
#define EMPTY 0
#define KING 4

typedef struct {
    int color;
    int king;
} piece;

typedef struct {
    piece board[BOARD_SIZE][BOARD_SIZE];
} board;

board new_board() {
    board b;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i % 2 == j % 2) {
                if (i < 3) {
                    b.board[i][j].color = BLACK;
                } else if (i > 4) {
                    b.board[i][j].color = WHITE;
                } else {
                    b.board[i][j].color = EMPTY;
                }
                b.board[i][j].king = 0;
            }
        }
    }
    return b;
}

void print_board(board b) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (b.board[i][j].color == EMPTY) {
                printf("  ");
            } else if (b.board[i][j].color == BLACK) {
                if (b.board[i][j].king) {
                    printf("Bk");
                } else {
                    printf("Bb");
                }
            } else {
                if (b.board[i][j].king) {
                    printf("Wk");
                } else {
                    printf("Wb");
                }
            }
        }
        printf("\n");
    }
}

int is_valid_move(board b, int color, int from_x, int from_y, int to_x, int to_y) {
    int diff_x = abs(to_x - from_x);
    int diff_y = abs(to_y - from_y);
    if (diff_x != diff_y || diff_x != 1 && diff_x != 2) {
        return 0;
    }
    if (b.board[from_x][from_y].color != color) {
        return 0;
    }
    if (b.board[to_x][to_y].color != EMPTY) {
        return 0;
    }
    if (diff_x == 2) {
        int jump_x = (from_x + to_x) / 2;
        int jump_y = (from_y + to_y) / 2;
        if (b.board[jump_x][jump_y].color != (color == BLACK ? WHITE : BLACK)) {
            return 0;
        }
    }
    return 1;
}

void make_move(board *b, int color, int from_x, int from_y, int to_x, int to_y) {
    if (is_valid_move(*b, color, from_x, from_y, to_x, to_y)) {
        b->board[to_x][to_y].color = b->board[from_x][from_y].color;
        b->board[to_x][to_y].king = b->board[from_x][from_y].king;
        b->board[from_x][from_y].color = EMPTY;
        if (abs(to_y - from_y) == 2) {
            int jump_x = (from_x + to_x) / 2;
            int jump_y = (from_y + to_y) / 2;
            b->board[jump_x][jump_y].color = EMPTY;
        }
        if (to_y == (color == BLACK ? 0 : 7)) {
            b->board[to_x][to_y].king = 1;
        }
    }
}

int has_valid_moves(board b, int color) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (b.board[i][j].color == color) {
                int king = b.board[i][j].king;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k != 0 || l != 0) {
                            int to_x = i + k;
                            int to_y = j + l;
                            if (to_x >= 0 && to_x < BOARD_SIZE && to_y >= 0 && to_y < BOARD_SIZE) {
                                if (is_valid_move(b, color, i, j, to_x, to_y)) {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

int is_game_over(board b) {
    return !has_valid_moves(b, BLACK) && !has_valid_moves(b, WHITE);
}

int main() {
    board b = new_board();
    int turn = BLACK;
    while (!is_game_over(b)) {
        int from_x, from_y, to_x, to_y;
        printf("Player %d's turn:\n", turn == BLACK ? 1 : 2);
        print_board(b);
        printf("Enter the coordinates of the piece you want to move (from x, y): ");
        scanf("%d %d", &from_x, &from_y);
        printf("Enter the coordinates of the square you want to move it to (to x, y): ");
        scanf("%d %d", &to_x, &to_y);
        if (is_valid_move(b, turn, from_x - 1, from_y - 1, to_x - 1, to_y - 1)) {
            make_move(&b, turn, from_x - 1, from_y - 1, to_x - 1, to_y - 1);
            turn = turn == BLACK ? WHITE : BLACK;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    print_board(b);
    if (has_valid_moves(b, BLACK)) {
        printf("Player 1 wins!\n");
    } else {
        printf("Player 2 wins!\n");
    }
    return 0;
}