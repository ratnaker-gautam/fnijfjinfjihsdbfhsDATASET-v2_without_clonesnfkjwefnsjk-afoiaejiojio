//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define WHITE_PIECE 'W'
#define BLACK_PIECE 'B'

char board[SIZE][SIZE];

void init_board() {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if ((r < 3) && ((r+c) % 2 != 0)) board[r][c] = BLACK_PIECE;
            else if ((r > 4) && ((r+c) % 2 != 0)) board[r][c] = WHITE_PIECE;
            else board[r][c] = EMPTY;
        }
    }
}

void print_board() {
    printf("  A B C D E F G H\n");
    for (int r = 0; r < SIZE; r++) {
        printf("%d ", r + 1);
        for (int c = 0; c < SIZE; c++) {
            printf("%c ", board[r][c]);
        }
        printf("\n");
    }
}

int is_valid_move(int sr, int sc, int dr, int dc, char player) {
    int d_row = dr - sr;
    int d_col = dc - sc;
    char opponent_piece = (player == WHITE_PIECE) ? BLACK_PIECE : WHITE_PIECE;

    if (board[dr][dc] != EMPTY) return 0;
    if ((player == WHITE_PIECE && d_row == 1 && abs(d_col) == 1) ||
        (player == BLACK_PIECE && d_row == -1 && abs(d_col) == 1) ||
        (abs(d_row) == 2 && abs(d_col) == 2 && board[sr + d_row / 2][sc + d_col / 2] == opponent_piece)) {
        return 1;
    }
    return 0;
}

void make_move(int sr, int sc, int dr, int dc) {
    board[dr][dc] = board[sr][sc];
    board[sr][sc] = EMPTY;

    if (abs(dr - sr) == 2) {
        int mid_row = (sr + dr) / 2;
        int mid_col = (sc + dc) / 2;
        board[mid_row][mid_col] = EMPTY;
    }
}

int is_game_over() {
    int w_count = 0, b_count = 0;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == WHITE_PIECE) w_count++;
            else if (board[r][c] == BLACK_PIECE) b_count++;
        }
    }
    return (w_count == 0 || b_count == 0);
}

void play_game() {
    char turn = WHITE_PIECE;
    while (1) {
        print_board();
        if (is_game_over()) {
            printf("%s wins!\n", (turn == WHITE_PIECE) ? "Black" : "White");
            break;
        }
        
        printf("Player %c's turn (e.g., A3 B4): ", turn);
        char src_col, dest_col;
        int src_row, dest_row;
        scanf(" %c%d %c%d", &src_col, &src_row, &dest_col, &dest_row);
        
        int sr = src_row - 1, sc = src_col - 'A', dr = dest_row - 1, dc = dest_col - 'A';

        if (is_valid_move(sr, sc, dr, dc, turn)) {
            make_move(sr, sc, dr, dc);
            turn = (turn == WHITE_PIECE) ? BLACK_PIECE : WHITE_PIECE;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

int main() {
    init_board();
    play_game();
    return 0;
}