//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x, y;
} position;

typedef struct {
    int player;  // 1 or 2
    int king;  // 0 or 1
} piece;

void init_board(piece board[][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    board[i][j].player = 1;
                    board[i][j].king = 0;
                } else if (i > 4) {
                    board[i][j].player = 2;
                    board[i][j].king = 0;
                } else {
                    board[i][j].player = 0;
                    board[i][j].king = 0;
                }
            } else {
                board[i][j].player = 0;
                board[i][j].king = 0;
            }
        }
    }
}

void print_board(piece board[][BOARD_SIZE]) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].player == 0) {
                printf(" ");
            } else if (board[i][j].player == 1) {
                printf("o");
            } else if (board[i][j].player == 2) {
                printf("x");
            }
            if (board[i][j].king) {
                printf("K");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(piece board[][BOARD_SIZE], position from, position to) {
    if (from.x < 0 || from.x >= BOARD_SIZE || from.y < 0 || from.y >= BOARD_SIZE) {
        return 0;
    }
    if (to.x < 0 || to.x >= BOARD_SIZE || to.y < 0 || to.y >= BOARD_SIZE) {
        return 0;
    }
    if (board[from.x][from.y].player == 0) {
        return 0;
    }
    if (board[to.x][to.y].player != 0) {
        return 0;
    }
    if (board[from.x][from.y].player == board[to.x][to.y].player) {
        return 0;
    }
    int dx = to.x - from.x;
    int dy = to.y - from.y;
    if (abs(dx) != abs(dy)) {
        return 0;
    }
    if (abs(dx) == 1) {
        return 1;
    }
    if (abs(dx) == 2) {
        if (board[(from.x + to.x) / 2][(from.y + to.y) / 2].player != 0) {
            return 1;
        }
    }
    return 0;
}

void make_move(piece board[][BOARD_SIZE], position from, position to) {
    board[to.x][to.y] = board[from.x][from.y];
    board[from.x][from.y].player = 0;
    if (to.x == 0 || to.x == BOARD_SIZE - 1) {
        board[to.x][to.y].king = 1;
    }
    int dx = to.x - from.x;
    int dy = to.y - from.y;
    if (abs(dx) == 2) {
        board[(from.x + to.x) / 2][(from.y + to.y) / 2].player = 0;
    }
}

int is_game_over(piece board[][BOARD_SIZE]) {
    int player1_count = 0;
    int player2_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].player == 1) {
                player1_count++;
            } else if (board[i][j].player == 2) {
                player2_count++;
            }
        }
    }
    if (player1_count == 0) {
        return 2;
    } else if (player2_count == 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    piece board[BOARD_SIZE][BOARD_SIZE];
    init_board(board);
    int player = 1;
    int game_over = 0;
    while (!game_over) {
        print_board(board);
        printf("Player %d's turn:\n", player);
        position from, to;
        printf("Enter the coordinates of the piece you want to move (e.g. a1): ");
        scanf("%c%d", &from.y, &from.x);
        from.x--;
        from.y -= 'a';
        printf("Enter the coordinates of the square you want to move to (e.g. a1): ");
        scanf("%c%d", &to.y, &to.x);
        to.x--;
        to.y -= 'a';
        if (is_valid_move(board, from, to)) {
            make_move(board, from, to);
            player = 3 - player;
        } else {
            printf("Invalid move.\n");
        }
        game_over = is_game_over(board);
    }
    print_board(board);
    printf("Player %d wins!\n", game_over);
    return 0;
}