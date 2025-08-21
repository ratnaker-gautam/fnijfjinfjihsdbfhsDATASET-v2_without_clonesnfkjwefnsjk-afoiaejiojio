//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    for (int r = 0; r < BOARD_SIZE; r++) 
        for (int c = 0; c < BOARD_SIZE; c++) 
            board[r][c] = EMPTY;

    for (int r = 0; r < 3; r++) 
        for (int c = (r % 2); c < BOARD_SIZE; c += 2) 
            board[r][c] = PLAYER1;

    for (int r = 5; r < 8; r++) 
        for (int c = (r % 2); c < BOARD_SIZE; c += 2) 
            board[r][c] = PLAYER2;
}

void print_board() {
    printf("  A B C D E F G H\n");
    for (int r = 0; r < BOARD_SIZE; r++) {
        printf("%d ", r + 1);
        for (int c = 0; c < BOARD_SIZE; c++) 
            printf("%c ", board[r][c]);
        printf("\n");
    }
}

int is_move_valid(int start_x, int start_y, int end_x, int end_y, char player) {
    if (end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) return 0;
    if (board[end_x][end_y] != EMPTY) return 0;

    int direction = player == PLAYER1 ? 1 : -1;
    if (end_x - start_x == direction && abs(end_y - start_y) == 1) return 1;
    
    if (abs(end_x - start_x) == 2 && abs(end_y - start_y) == 2) {
        int mid_x = (start_x + end_x) / 2;
        int mid_y = (start_y + end_y) / 2;
        if (board[mid_x][mid_y] != EMPTY && board[mid_x][mid_y] != player) return 1;
    }

    return 0;
}

void make_move(int start_x, int start_y, int end_x, int end_y) {
    char player = board[start_x][start_y];
    board[end_x][end_y] = player;
    board[start_x][start_y] = EMPTY;

    if (abs(end_x - start_x) == 2) {
        int mid_x = (start_x + end_x) / 2;
        int mid_y = (start_y + end_y) / 2;
        board[mid_x][mid_y] = EMPTY;
    }
}

int main() {
    int start_x, start_y, end_x, end_y;
    char player = PLAYER1;
    init_board();
    
    while (1) {
        print_board();
        printf("%c's turn. Enter move (e.g., A3-B4): ", player);
        char start_col, end_col;
        int start_row, end_row;
        scanf(" %c%d-%c%d", &start_col, &start_row, &end_col, &end_row);
        
        start_x = start_row - 1;
        start_y = start_col - 'A';
        end_x = end_row - 1;
        end_y = end_col - 'A';

        if (board[start_x][start_y] != player) {
            printf("Invalid move: not your piece.\n");
            continue;
        }

        if (is_move_valid(start_x, start_y, end_x, end_y, player)) {
            make_move(start_x, start_y, end_x, end_y);
            player = (player == PLAYER1) ? PLAYER2 : PLAYER1;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    
    return 0;
}