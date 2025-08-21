//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} GameState;

void initialize_board(GameState *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    game->board[0][0] = game->board[0][7] = WHITE;
    game->board[0][1] = game->board[0][6] = WHITE;
    game->board[0][2] = game->board[0][5] = WHITE;
    game->board[0][3] = WHITE;
    game->board[0][4] = WHITE;

    game->board[7][0] = game->board[7][7] = BLACK;
    game->board[7][1] = game->board[7][6] = BLACK;
    game->board[7][2] = game->board[7][5] = BLACK;
    game->board[7][3] = BLACK;
    game->board[7][4] = BLACK;
    
    game->current_player = WHITE;
}

void print_board(GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; ++i) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(GameState *game, int start_x, int start_y, int end_x, int end_y) {
    if (start_x < 0 || start_x >= BOARD_SIZE || start_y < 0 || start_y >= BOARD_SIZE ||
        end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    
    char piece = game->board[start_x][start_y];
    if (piece == EMPTY || piece != game->current_player) {
        return 0; // Move must be to a piece of current player
    }

    // Simplified move validation (to be improved)
    if (game->board[end_x][end_y] == EMPTY || game->board[end_x][end_y] != game->current_player) {
        return 1; // Valid move
    }
    
    return 0; // Invalid move
}

void switch_player(GameState *game) {
    game->current_player = (game->current_player == WHITE) ? BLACK : WHITE;
}

void make_move(GameState *game, int start_x, int start_y, int end_x, int end_y) {
    game->board[end_x][end_y] = game->board[start_x][start_y];
    game->board[start_x][start_y] = EMPTY;
}

void ai_move(GameState *game) {
    // Very basic AI that moves any piece randomly
    int start_x, start_y, end_x, end_y;
    do {
        start_x = rand() % BOARD_SIZE;
        start_y = rand() % BOARD_SIZE;
        end_x = rand() % BOARD_SIZE;
        end_y = rand() % BOARD_SIZE;
    } while (!is_valid_move(game, start_x, start_y, end_x, end_y));
    
    make_move(game, start_x, start_y, end_x, end_y);
    printf("AI moved from (%d, %d) to (%d, %d)\n", start_x, start_y, end_x, end_y);
}

int main() {
    GameState game;
    initialize_board(&game);
    print_board(&game);

    while (1) {
        printf("Current player: %c\n", game.current_player);
        int start_x, start_y, end_x, end_y;

        // Player's turn
        printf("Enter move (e.g., e2 e4): ");
        char from[3], to[3];
        scanf("%s %s", from, to);
        
        start_x = 8 - (from[1] - '0');
        start_y = from[0] - 'a';
        end_x = 8 - (to[1] - '0');
        end_y = to[0] - 'a';

        if (is_valid_move(&game, start_x, start_y, end_x, end_y)) {
            make_move(&game, start_x, start_y, end_x, end_y);
            print_board(&game);
            switch_player(&game);
        } else {
            printf("Invalid move, try again.\n");
            continue;
        }

        // AI's turn
        ai_move(&game);
        print_board(&game);
        switch_player(&game);
    }

    return 0;
}