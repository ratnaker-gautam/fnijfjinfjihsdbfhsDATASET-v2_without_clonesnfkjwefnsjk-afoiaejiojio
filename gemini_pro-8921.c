//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define BOARD_SIZE 8
#define NUM_PIECES 16

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int type; // 0 for normal, 1 for king
} Piece;

typedef struct {
    Piece pieces[NUM_PIECES];
    int turn; // 0 for player 1, 1 for player 2
} Game;

// Initialize the game board
void init_game(Game *game) {
    for (int i = 0; i < NUM_PIECES; i++) {
        if (i < 8) {
            game->pieces[i] = (Piece) { .position = { .x = i, .y = 0 }, .type = 0 };
        } else {
            game->pieces[i] = (Piece) { .position = { .x = i - 8, .y = 1 }, .type = 0 };
        }
    }
    game->turn = 0;
}

// Print the game board
void print_board(Game *game) {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            Piece piece = game->pieces[y * BOARD_SIZE + x];
            if (piece.type == 0) {
                printf("O");
            } else {
                printf("X");
            }
        }
        printf("\n");
    }
}

// Check if a move is valid
int is_valid_move(Game *game, Position from, Position to) {
    Piece piece = game->pieces[from.y * BOARD_SIZE + from.x];
    if (piece.type == 0) {
        // Normal piece can only move forward
        if (to.y < from.y) {
            return 0;
        }
    }
    // Check if the destination is empty
    if (game->pieces[to.y * BOARD_SIZE + to.x].type != 0) {
        return 0;
    }
    // Check if the move is diagonal
    if (abs(to.x - from.x) != abs(to.y - from.y)) {
        return 0;
    }
    // Check if the move is one square forward
    if (abs(to.x - from.x) != 1 && abs(to.y - from.y) != 1) {
        return 0;
    }
    return 1;
}

// Make a move
void make_move(Game *game, Position from, Position to) {
    Piece piece = game->pieces[from.y * BOARD_SIZE + from.x];
    // Check if the move is valid
    if (!is_valid_move(game, from, to)) {
        return;
    }
    // Move the piece
    game->pieces[to.y * BOARD_SIZE + to.x] = piece;
    game->pieces[from.y * BOARD_SIZE + from.x] = (Piece) { .position = { .x = -1, .y = -1 }, .type = 0 };
    // Check if the piece has reached the other side of the board
    if (piece.type == 0 && to.y == BOARD_SIZE - 1) {
        piece.type = 1; // Promote the piece to a king
    }
    // Change turns
    game->turn = 1 - game->turn;
}

// Check if the game is over
int is_game_over(Game *game) {
    int num_pieces[2] = { 0, 0 };
    for (int i = 0; i < NUM_PIECES; i++) {
        Piece piece = game->pieces[i];
        if (piece.type != 0) {
            num_pieces[game->turn]++;
        }
    }
    return num_pieces[game->turn] == 0;
}

// Play the game
void play_game() {
    Game game;
    init_game(&game);
    while (!is_game_over(&game)) {
        print_board(&game);
        Position from, to;
        printf("Player %d's turn:\n", game.turn + 1);
        printf("Enter the position of the piece you want to move (x, y): ");
        scanf("%d %d", &from.x, &from.y);
        printf("Enter the position you want to move to (x, y): ");
        scanf("%d %d", &to.x, &to.y);
        make_move(&game, from, to);
    }
    print_board(&game);
    if (game.turn == 0) {
        printf("Player 2 wins!\n");
    } else {
        printf("Player 1 wins!\n");
    }
}

int main() {
    play_game();
    return 0;
}