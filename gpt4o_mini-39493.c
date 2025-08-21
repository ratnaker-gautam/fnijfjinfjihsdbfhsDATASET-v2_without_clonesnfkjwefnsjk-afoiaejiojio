//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    PLAYER1,
    PLAYER2,
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Game;

void initialize_board(Game *game);
void print_board(Game *game);
bool is_valid_move(Game *game, int player, int start_row, int start_col, int end_row, int end_col);
bool move_piece(Game *game, int player, int start_row, int start_col, int end_row, int end_col);
bool is_winner(Game *game, int player);
bool has_available_moves(Game *game, int player);

int main() {
    Game game;
    initialize_board(&game);
    
    int player_turn = PLAYER1;
    int start_row, start_col, end_row, end_col;

    while (true) {
        print_board(&game);
        printf("Player %d's turn. Enter your move (start_row start_col end_row end_col): ", player_turn);
        scanf("%d %d %d %d", &start_row, &start_col, &end_row, &end_col);

        if (move_piece(&game, player_turn, start_row, start_col, end_row, end_col)) {
            if (is_winner(&game, player_turn)) {
                print_board(&game);
                printf("Player %d wins!\n", player_turn);
                break;
            }
            player_turn = (player_turn == PLAYER1) ? PLAYER2 : PLAYER1;
        } else {
            printf("Invalid move, try again!\n");
        }

        if (!has_available_moves(&game, player_turn)) {
            print_board(&game);
            printf("Player %d has no moves left. Player %d wins!\n", player_turn, (player_turn == PLAYER1) ? PLAYER2 : PLAYER1);
            break;
        }
    }

    return 0;
}

void initialize_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            game->board[i][j] = PLAYER1;
        }
    }
    for (int i = 5; i < 8; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            game->board[i][j] = PLAYER2;
        }
    }
}

void print_board(Game *game) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece;
            switch (game->board[i][j]) {
                case EMPTY: piece = '.'; break;
                case PLAYER1: piece = 'X'; break;
                case PLAYER2: piece = 'O'; break;
                default: piece = '?'; break;
            }
            printf("%c ", piece);
        }
        printf("\n");
    }
}

bool is_valid_move(Game *game, int player, int start_row, int start_col, int end_row, int end_col) {
    int direction = (player == PLAYER1) ? 1 : -1;

    if (start_row < 0 || start_row >= BOARD_SIZE || start_col < 0 || start_col >= BOARD_SIZE ||
        end_row < 0 || end_row >= BOARD_SIZE || end_col < 0 || end_col >= BOARD_SIZE) {
        return false;
    }

    if (game->board[start_row][start_col] != player || game->board[end_row][end_col] != EMPTY) {
        return false;
    }

    if (end_row == start_row + direction && (end_col == start_col + 1 || end_col == start_col - 1)) {
        return true;
    } else if (end_row == start_row + 2 * direction && (end_col == start_col + 2 || end_col == start_col - 2) &&
               game->board[start_row + direction][(start_col + end_col) / 2] != EMPTY) {
        return true;
    }

    return false;
}

bool move_piece(Game *game, int player, int start_row, int start_col, int end_row, int end_col) {
    if (is_valid_move(game, player, start_row, start_col, end_row, end_col)) {
        game->board[end_row][end_col] = player;
        game->board[start_row][start_col] = EMPTY;

        if (abs(end_row - start_row) == 2) {
            int jumped_row = (start_row + end_row) / 2;
            int jumped_col = (start_col + end_col) / 2;
            game->board[jumped_row][jumped_col] = EMPTY;
        }
        return true;
    }
    return false;
}

bool is_winner(Game *game, int player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == player) {
                return false;
            }
        }
    }
    return true;
}

bool has_available_moves(Game *game, int player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == player) {
                if (is_valid_move(game, player, i, j, i + 1, j + 1) || 
                    is_valid_move(game, player, i, j, i + 1, j - 1) || 
                    is_valid_move(game, player, i, j, i + 2, j + 2) || 
                    is_valid_move(game, player, i, j, i + 2, j - 2)) {
                    return true;
                }
            }
        }
    }
    return false;
}