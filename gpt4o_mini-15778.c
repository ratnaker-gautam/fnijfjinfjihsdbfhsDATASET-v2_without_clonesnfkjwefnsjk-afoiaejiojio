//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int player_turn;
} Game;

void initialize_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i % 2 != j % 2) {
                if (i < 3) {
                    game->board[i][j] = PLAYER2;
                } else if (i > 4) {
                    game->board[i][j] = PLAYER1;
                } else {
                    game->board[i][j] = EMPTY;
                }
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
}

void print_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == PLAYER1) {
                printf("X ");
            } else if (game->board[i][j] == PLAYER2) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("  A B C D E F G H\n");
}

int is_valid_move(Game *game, int src_row, int src_col, int dest_row, int dest_col) {
    // Check the move is within bounds
    if (dest_row < 0 || dest_row >= BOARD_SIZE || dest_col < 0 || dest_col >= BOARD_SIZE) {
        return 0;
    }
    // Check if the destination is empty
    if (game->board[dest_row][dest_col] != EMPTY) {
        return 0;
    }
    // Check if moving diagonally
    if (abs(src_row - dest_row) != abs(src_col - dest_col)) {
        return 0;
    }
    // Check if moving the correct distance
    if (abs(src_row - dest_row) == 1) {
        return (game->board[src_row][src_col] == (game->player_turn == 0 ? PLAYER1 : PLAYER2));
    } else if (abs(src_row - dest_row) == 2) {
        // Check if there's an opponent piece to jump over
        int mid_row = (src_row + dest_row) / 2;
        int mid_col = (src_col + dest_col) / 2;
        return (game->board[mid_row][mid_col] == (game->player_turn == 0 ? PLAYER2 : PLAYER1));
    }
    return 0;
}

void move_piece(Game *game, int src_row, int src_col, int dest_row, int dest_col) {
    if (abs(src_row - dest_row) == 2) {
        // Remove the captured piece
        int mid_row = (src_row + dest_row) / 2;
        int mid_col = (src_col + dest_col) / 2;
        game->board[mid_row][mid_col] = EMPTY;
    }
    game->board[dest_row][dest_col] = game->board[src_row][src_col];
    game->board[src_row][src_col] = EMPTY;
}

int has_winner(Game *game) {
    int player1_count = 0, player2_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == PLAYER1) {
                player1_count++;
            } else if (game->board[i][j] == PLAYER2) {
                player2_count++;
            }
        }
    }

    if (player1_count == 0) {
        printf("Player 2 wins!\n");
        return 1;
    } else if (player2_count == 0) {
        printf("Player 1 wins!\n");
        return 1;
    }

    return 0;
}

void switch_turn(Game *game) {
    game->player_turn = 1 - game->player_turn;
}

int main() {
    Game game;
    initialize_board(&game);
    char src_col, dest_col;
    int src_row, dest_row;

    while (1) {
        print_board(&game);
        printf("Player %d's turn. Enter your move (e.g., A6 B5): ", game.player_turn + 1);
        scanf(" %c%d %c%d", &src_col, &src_row, &dest_col, &dest_row);

        // Convert input to board indices
        src_col -= 'A';
        src_row = BOARD_SIZE - src_row;
        dest_col -= 'A';
        dest_row = BOARD_SIZE - dest_row;

        if (is_valid_move(&game, src_row, src_col, dest_row, dest_col)) {
            move_piece(&game, src_row, src_col, dest_row, dest_col);
            if (has_winner(&game)) {
                break;
            }
            switch_turn(&game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    return 0;
}