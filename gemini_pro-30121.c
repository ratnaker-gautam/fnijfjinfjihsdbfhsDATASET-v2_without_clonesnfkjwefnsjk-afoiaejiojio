//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE 2

typedef struct {
    int row;
    int col;
} position;

typedef struct {
    int player;
    position positions[12];
    int num_positions;
} player;

player players[2];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    players[BLACK].positions[players[BLACK].num_positions].row = i;
                    players[BLACK].positions[players[BLACK].num_positions].col = j;
                    players[BLACK].num_positions++;
                } else if (i > 4) {
                    players[WHITE].positions[players[WHITE].num_positions].row = i;
                    players[WHITE].positions[players[WHITE].num_positions].col = j;
                    players[WHITE].num_positions++;
                }
            }
        }
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    printf("B ");
                } else if (i > 4) {
                    printf("W ");
                } else {
                    printf("  ");
                }
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(player *player, position *from, position *to) {
    if (from->row == to->row && from->col == to->col) {
        return 0;
    }
    if ((to->row - from->row) * (to->col - from->col) != 1) {
        return 0;
    }
    if (player->player == BLACK) {
        if (from->row > to->row) {
            return 0;
        }
    } else {
        if (from->row < to->row) {
            return 0;
        }
    }
    return 1;
}

int is_capture_move(player *player, position *from, position *to) {
    if (abs(to->row - from->row) != 2 || abs(to->col - from->col) != 2) {
        return 0;
    }
    position middle;
    middle.row = (from->row + to->row) / 2;
    middle.col = (from->col + to->col) / 2;
    for (int i = 0; i < players[player->player == BLACK ? WHITE : BLACK].num_positions; i++) {
        if (players[player->player == BLACK ? WHITE : BLACK].positions[i].row == middle.row && players[player->player == BLACK ? WHITE : BLACK].positions[i].col == middle.col) {
            return 1;
        }
    }
    return 0;
}

int make_move(player *player, position *from, position *to) {
    if (!is_valid_move(player, from, to)) {
        return 0;
    }
    if (is_capture_move(player, from, to)) {
        for (int i = 0; i < players[player->player == BLACK ? WHITE : BLACK].num_positions; i++) {
            if (players[player->player == BLACK ? WHITE : BLACK].positions[i].row == (from->row + to->row) / 2 && players[player->player == BLACK ? WHITE : BLACK].positions[i].col == (from->col + to->col) / 2) {
                players[player->player == BLACK ? WHITE : BLACK].positions[i].row = -1;
                players[player->player == BLACK ? WHITE : BLACK].positions[i].col = -1;
                players[player->player == BLACK ? WHITE : BLACK].num_positions--;
                break;
            }
        }
    }
    for (int i = 0; i < player->num_positions; i++) {
        if (player->positions[i].row == from->row && player->positions[i].col == from->col) {
            player->positions[i].row = to->row;
            player->positions[i].col = to->col;
            break;
        }
    }
    return 1;
}

int is_game_over() {
    for (int i = 0; i < 2; i++) {
        if (players[i].num_positions == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    init_board();
    int current_player = BLACK;
    while (!is_game_over()) {
        print_board();
        printf("Player %d's turn:\n", current_player);
        position from, to;
        printf("From: ");
        scanf("%d %d", &from.row, &from.col);
        printf("To: ");
        scanf("%d %d", &to.row, &to.col);
        if (make_move(&players[current_player], &from, &to)) {
            current_player = current_player == BLACK ? WHITE : BLACK;
        } else {
            printf("Invalid move!\n");
        }
    }
    print_board();
    printf("Player %d wins!\n", current_player == BLACK ? WHITE : BLACK);
    return 0;
}