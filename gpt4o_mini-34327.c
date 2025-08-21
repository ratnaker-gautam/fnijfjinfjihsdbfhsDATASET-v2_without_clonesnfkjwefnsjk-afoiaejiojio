//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef enum {
    EMPTY, PLAYER1, PLAYER2
} Piece;

typedef struct {
    Piece board[SIZE][SIZE];
    bool player1_turn;
} GameState;

void initialize_board(GameState *game) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) {
                    game->board[i][j] = PLAYER1;
                } else if (i > 4) {
                    game->board[i][j] = PLAYER2;
                } else {
                    game->board[i][j] = EMPTY;
                }
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->player1_turn = true;
}

void print_board(GameState *game) {
    printf("  A B C D E F G H\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for(int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                printf("  "); // Empty square
            } else {
                switch (game->board[i][j]) {
                    case PLAYER1:
                        printf("X "); // Player 1
                        break;
                    case PLAYER2:
                        printf("O "); // Player 2
                        break;
                    default:
                        printf(". ");
                        break;
                }
            }
        }
        printf("\n");
    }
}

bool is_valid_move(int start_x, int start_y, int end_x, int end_y, GameState *game) {
    if (end_x < 0 || end_x >= SIZE || end_y < 0 || end_y >= SIZE) {
        return false; // Move out of bounds
    }
    if (game->board[end_x][end_y] != EMPTY) {
        return false; // End square is not empty
    }
    if (game->player1_turn) {
        if (start_x > end_x || (end_x - start_x) > 1 || abs(end_y - start_y) != 1) {
            return false; // Invalid move for Player 1
        }
    } else {
        if (end_x > start_x || (start_x - end_x) > 1 || abs(end_y - start_y) != 1) {
            return false; // Invalid move for Player 2
        }
    }
    return true;
}

void move_piece(int start_x, int start_y, int end_x, int end_y, GameState *game) {
    game->board[end_x][end_y] = game->board[start_x][start_y];
    game->board[start_x][start_y] = EMPTY;
}

bool check_for_winner(GameState *game) {
    int player1_count = 0, player2_count = 0;
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == PLAYER1) {
                player1_count++;
            } else if (game->board[i][j] == PLAYER2) {
                player2_count++;
            }
        }
    }
    if (player1_count == 0) {
        printf("Player 2 wins!\n");
        return true;
    }
    if (player2_count == 0) {
        printf("Player 1 wins!\n");
        return true;
    }
    return false;
}

int main() {
    GameState game;
    initialize_board(&game);
    char start_col, end_col;
    int start_row, end_row;

    while (true) {
        print_board(&game);
        printf("Player %d's turn. Enter move (e.g., A3 B4): ", game.player1_turn ? 1 : 2);
        scanf(" %c%d %c%d", &start_col, &start_row, &end_col, &end_row);
        start_row -= 1; // Convert to 0-indexed
        end_row -= 1; // Convert to 0-indexed
        start_col = start_col - 'A';
        end_col = end_col - 'A';

        if (is_valid_move(start_row, start_col, end_row, end_col, &game)) {
            move_piece(start_row, start_col, end_row, end_col, &game);
            game.player1_turn = !game.player1_turn; // Switch turn
        } else {
            printf("Invalid move. Try again.\n");
        }

        if (check_for_winner(&game)) {
            print_board(&game);
            break;
        }
    }
    return 0;
}