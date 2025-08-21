//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } PieceType;
typedef struct {
    PieceType type;
    int row;
    int col;
} Piece;

typedef struct {
    Piece *board[BOARD_SIZE][BOARD_SIZE];
    int player1_pieces;
    int player2_pieces;
} Game;

void initialize_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = NULL;
        }
    }
    
    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            game->board[i][j] = (Piece *)malloc(sizeof(Piece));
            game->board[i][j]->type = PLAYER1;
            game->board[i][j]->row = i;
            game->board[i][j]->col = j;
            game->player1_pieces++;
        }
    }

    for (int i = 5; i < 8; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            game->board[i][j] = (Piece *)malloc(sizeof(Piece));
            game->board[i][j]->type = PLAYER2;
            game->board[i][j]->row = i;
            game->board[i][j]->col = j;
            game->player2_pieces++;
        }
    }
}

void print_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == NULL) {
                printf(". ");
            } else if (game->board[i][j]->type == PLAYER1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
    printf("Player 1 pieces: %d\n", game->player1_pieces);
    printf("Player 2 pieces: %d\n", game->player2_pieces);
}

int is_valid_move(Game *game, int from_row, int from_col, int to_row, int to_col) {
    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[to_row][to_col] != NULL) {
        return 0;
    }
    if (game->board[from_row][from_col]->type == PLAYER1) {
        if (to_row - from_row == 1 && abs(to_col - from_col) == 1) {
            return 1; // regular move
        }
    } else {
        if (from_row - to_row == 1 && abs(to_col - from_col) == 1) {
            return 1; // regular move
        }
    }
    return 0;
}

void move_piece(Game *game, int from_row, int from_col, int to_row, int to_col) {
    Piece *piece_to_move = game->board[from_row][from_col];
    game->board[to_row][to_col] = piece_to_move;
    game->board[from_row][from_col] = NULL;
    piece_to_move->row = to_row;
    piece_to_move->col = to_col;
}

int main() {
    Game game;
    game.player1_pieces = 0;
    game.player2_pieces = 0;
    initialize_board(&game);

    int from_row, from_col, to_row, to_col;
    int current_player = 1;

    while (game.player1_pieces > 0 && game.player2_pieces > 0) {
        print_board(&game);
        printf("Player %d turn. Enter move (from_row from_col to_row to_col): ", current_player);
        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

        if (is_valid_move(&game, from_row, from_col, to_row, to_col)) {
            move_piece(&game, from_row, from_col, to_row, to_col);
            if (current_player == 1) {
                current_player = 2;
            } else {
                current_player = 1;
            }
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    
    print_board(&game);
    printf("Player %d wins!\n", game.player1_pieces > 0 ? 1 : 2);
    
    // Free allocated memory
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game.board[i][j] != NULL) {
                free(game.board[i][j]);
            }
        }
    }

    return 0;
}