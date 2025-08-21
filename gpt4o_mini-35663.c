//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef struct {
    char piece;
    bool is_white;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE]; // Game board
    bool white_turn;                       // Whose turn it is
} ChessGame;

void initialize_board(ChessGame *game) {
    char *initial_row1 = "rnbqkbnr";
    char *initial_row2 = "pppppppp";
    char *initial_row7 = "PPPPPPPP";
    char *initial_row8 = "RNBQKBNR";
    
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            game->board[row][col].piece = ' ';
            game->board[row][col].is_white = false;
        }
    }
    
    for (int col = 0; col < BOARD_SIZE; col++) {
        game->board[0][col].piece = initial_row8[col];
        game->board[0][col].is_white = false;
        game->board[1][col].piece = initial_row2[col];
        game->board[1][col].is_white = false;
        game->board[6][col].piece = initial_row7[col];
        game->board[6][col].is_white = true;
        game->board[7][col].piece = initial_row1[col];
        game->board[7][col].is_white = true;
    }

    game->white_turn = true; // White goes first
}

void print_board(ChessGame *game) {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d|", BOARD_SIZE - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf(" %c", game->board[row][col].piece);
        }
        printf(" |\n");
    }
    printf(" +----------------+\n");
}

bool valid_move(int from_x, int from_y, int to_x, int to_y, ChessGame *game) {
    // For simplicity sake, let's allow moves just like rook for now
    if (from_x == to_x || from_y == to_y) {
        return true;
    }
    return false;
}

void make_move(int from_x, int from_y, int to_x, int to_y, ChessGame *game) {
    if (valid_move(from_x, from_y, to_x, to_y, game)) {
        game->board[to_y][to_x] = game->board[from_y][from_x];
        game->board[from_y][from_x].piece = ' ';
        game->board[from_y][from_x].is_white = false;
        game->white_turn = !game->white_turn; // Toggle turn
    } else {
        printf("The move is invalid! Try another one!\n");
    }
}

void player_turn(ChessGame *game) {
    char from_col, to_col;
    int from_row, to_row;
    printf("Your turn! Enter move (e.g. e2 e4): ");
    scanf(" %c%d %c%d", &from_col, &from_row, &to_col, &to_row);

    int from_x = from_col - 'a';
    int from_y = BOARD_SIZE - from_row;
    int to_x = to_col - 'a';
    int to_y = BOARD_SIZE - to_row;

    if (game->board[from_y][from_x].is_white != game->white_turn) {
        printf("It's not your turn!\n");
        return;
    }

    make_move(from_x, from_y, to_x, to_y, game);
}

int main() {
    ChessGame game;
    initialize_board(&game);
    while (true) {
        print_board(&game);
        player_turn(&game);
    }
    return 0;
}