//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 1 for White's turn, -1 for Black's turn
} ChessGame;

void initialize_board(ChessGame *game) {
    char initial_board[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
    };
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = initial_board[i][j];
        }
    }
    game->turn = 1; // White starts
}

void print_board(const ChessGame *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j] == ' ' ? '.' : game->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(ChessGame *game, int start_x, int start_y, int end_x, int end_y) {
    // Very basic validation
    char piece = game->board[start_x][start_y];
    if (piece == ' ') return 0; // No piece to move
    if ((game->turn == 1 && piece >= 'a') || (game->turn == -1 && piece <= 'Z')) return 0; // Wrong turn
    if (end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) return 0; // Out of bounds
    return 1; // Accept the move for now
}

void make_move(ChessGame *game, int start_x, int start_y, int end_x, int end_y) {
    game->board[end_x][end_y] = game->board[start_x][start_y];
    game->board[start_x][start_y] = ' ';
    game->turn *= -1; // Change turn
}

void ai_move(ChessGame *game) {
    int start_x, start_y, end_x, end_y;
    do {
        start_x = rand() % BOARD_SIZE;
        start_y = rand() % BOARD_SIZE;
        end_x = rand() % BOARD_SIZE;
        end_y = rand() % BOARD_SIZE;
    } while (!is_valid_move(game, start_x, start_y, end_x, end_y));
    
    make_move(game, start_x, start_y, end_x, end_y);
}

void player_move(ChessGame *game) {
    char move[5];
    printf("Enter your move (e.g., e2 e4): ");
    scanf("%s", move);

    int start_x = 8 - (move[1] - '0'); // Convert to array indices
    int start_y = move[0] - 'a';       // Convert to array indices
    int end_x = 8 - (move[4] - '0'); 
    int end_y = move[3] - 'a';

    if (is_valid_move(game, start_x, start_y, end_x, end_y)) {
        make_move(game, start_x, start_y, end_x, end_y);
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    srand(time(NULL));
    ChessGame game;
    initialize_board(&game);

    while (1) {
        print_board(&game);
        if (game.turn == 1) {
            player_move(&game); // Player plays
        } else {
            ai_move(&game); // AI plays
        }
    }

    return 0;
}