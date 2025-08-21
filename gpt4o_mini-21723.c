//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} Game;

void init_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3)
                    game->board[i][j] = 'b'; // black pieces
                else if (i > 4)
                    game->board[i][j] = 'r'; // red pieces
                else
                    game->board[i][j] = ' '; // empty square
            } else {
                game->board[i][j] = ' '; // empty square
            }
        }
    }
    game->current_player = 'r'; // red goes first
}

void print_board(Game *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, char *move) {
    if (move[0] < 'a' || move[0] > 'h' || move[1] < '1' || move[1] > '8')
        return 0;
    
    int src_x = 8 - (move[1] - '0');
    int src_y = move[0] - 'a';
    
    if (game->board[src_x][src_y] != game->current_player)
        return 0; // not player's piece

    // Simple move validation (can improve according to rules)
    return 1;
}

void swap_piece(Game *game, int x1, int y1, int x2, int y2) {
    game->board[x2][y2] = game->board[x1][y1];
    game->board[x1][y1] = ' ';
}

void switch_player(Game *game) {
    game->current_player = (game->current_player == 'r') ? 'b' : 'r';
}

void play_game() {
    Game game;
    init_board(&game);
    char move[3]; // to hold moves like "a3 b4"

    while (1) {
        print_board(&game);
        printf("Player %c, enter your move (e.g., a3 b4): ", game.current_player);
        if (!fgets(move, sizeof(move), stdin)) {
            fprintf(stderr, "Error reading input.\n");
            continue;
        }

        if (move[0] == 'q') break; // quit by typing 'q'

        if (is_valid_move(&game, move)) {
            int src_x = 8 - (move[1] - '0');
            int src_y = move[0] - 'a';
            int dest_x = src_x - 1; // move up one space for simplicity
            int dest_y = src_y + 1; // move right for simplicity

            if (dest_x >= 0 && dest_x < BOARD_SIZE && dest_y >= 0 && dest_y < BOARD_SIZE) {
                swap_piece(&game, src_x, src_y, dest_x, dest_y);
                switch_player(&game);
            }
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Checkers Game!\n");
    play_game();
    printf("Game over! Thanks for playing.\n");
    return 0;
}