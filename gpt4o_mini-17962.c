//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 100

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 0 for White, 1 for Black
} ChessGame;

void initialize_board(ChessGame *game) {
    const char *initial_board[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(game->board[i], initial_board[i]);
    }
    game->turn = 0; // White starts
}

void print_board(ChessGame *game) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid_move(ChessGame *game, int start_x, int start_y, int end_x, int end_y) {
    char piece = game->board[start_x][start_y];
    if (piece == '.') return 0; // No piece at start
    int is_white = (piece >= 'A' && piece <= 'Z');
    if ((game->turn == 0 && is_white) || (game->turn == 1 && !is_white)) {
        // Add simple validation rules here based on piece type
        return 1; // Placeholder for validation (always valid!)
    }
    return 0; // Wrong turn
}

void make_move(ChessGame *game, int start_x, int start_y, int end_x, int end_y) {
    game->board[end_x][end_y] = game->board[start_x][start_y];
    game->board[start_x][start_y] = '.';
    game->turn = 1 - game->turn; // Switch turn
}

void get_player_move(ChessGame *game) {
    int start_x, start_y, end_x, end_y;
    printf("Enter your move (start_x start_y end_x end_y): ");
    scanf("%d %d %d %d", &start_x, &start_y, &end_x, &end_y);
    
    if (is_valid_move(game, start_x, start_y, end_x, end_y)) {
        make_move(game, start_x, start_y, end_x, end_y);
    } else {
        printf("Invalid move! Try again.\n");
    }
}

void ai_move(ChessGame *game) {
    // Simple AI that makes random valid moves
    int start_x, start_y, end_x, end_y;
    
    do {
        start_x = rand() % BOARD_SIZE;
        start_y = rand() % BOARD_SIZE;
        end_x = rand() % BOARD_SIZE;
        end_y = rand() % BOARD_SIZE;
    } while (!is_valid_move(game, start_x, start_y, end_x, end_y));

    printf("AI moves from (%d,%d) to (%d,%d)\n", start_x, start_y, end_x, end_y);
    make_move(game, start_x, start_y, end_x, end_y);
}

int main() {
    ChessGame game;
    initialize_board(&game);
    print_board(&game);
    
    while (1) {
        if (game.turn == 0) { // Player's turn
            get_player_move(&game);
        } else { // AI's turn
            ai_move(&game);
        }
        print_board(&game);
    }
    
    return 0;
}