//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

const char *pieces = "♜♞♝♟♖♘♗♔♔"; // Chess pieces in unicode - because why not add some flair!

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    bool white_to_move;
} ChessGame;

void initialize_board(ChessGame *game) {
    const char *initial_setup[] = {
        "♜♞♝♛♚♝♞♜",
        "♟♟♟♟♟♟♟♟",
        "        ",
        "        ",
        "        ",
        "        ",
        "♙♙♙♙♙♙♙♙",
        "♖♘♗♕♔♗♘♖"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = (i < 2 || i > 5) ? initial_setup[i][j] : EMPTY;
        }
    }
    game->white_to_move = true;
}

void print_board(const ChessGame *game) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j] == EMPTY ? '.' : game->board[i][j]);
        }
        printf("%d\n", BOARD_SIZE - i);
    }
    printf("  a b c d e f g h\n");
}

bool is_valid_move(int src_x, int src_y, int dest_x, int dest_y, ChessGame *game) {
    // Check if the move is out of bounds or if you are trying to move to your own piece.
    if (src_x < 0 || src_x >= BOARD_SIZE || src_y < 0 || src_y >= BOARD_SIZE ||
        dest_x < 0 || dest_x >= BOARD_SIZE || dest_y < 0 || dest_y >= BOARD_SIZE) {
        printf("That's off the board! Last time I checked, we have boundaries!\n");
        return false;
    }
    
    char move_piece = game->board[src_x][src_y];
    char dest_piece = game->board[dest_x][dest_y];
    
    if ((game->white_to_move && (move_piece == EMPTY || (dest_piece != EMPTY && dest_piece < '♙'))) ||
        (!game->white_to_move && (move_piece == EMPTY || (dest_piece != EMPTY && dest_piece > '♙')))) {
        printf("Seems like you are trying to eat your own piece, right? Delicious but illegal!\n");
        return false;
    }
    
    // You can nerd out on actual chess rules later, right now let’s allow every move.
    return true;
}

void make_move(int src_x, int src_y, int dest_x, int dest_y, ChessGame *game) {
    game->board[dest_x][dest_y] = game->board[src_x][src_y];
    game->board[src_x][src_y] = EMPTY;
    game->white_to_move = !game->white_to_move;
}

void take_input(ChessGame *game) {
    char input[5];
    while(true) {
        printf("%s to move. Enter your move (e.g., e2 e4): ", 
            game->white_to_move ? "White" : "Black");
        fgets(input, sizeof(input), stdin);
        
        if (strcmp(input, "exit\n") == 0) {
            printf("Bye! Don't forget your pieces on the board.\n");
            exit(0);
        }

        int src_x = BOARD_SIZE - (input[1] - '0');
        int src_y = input[0] - 'a';
        int dest_x = BOARD_SIZE - (input[4] - '0');
        int dest_y = input[3] - 'a';

        if (is_valid_move(src_x, src_y, dest_x, dest_y, game)) {
            make_move(src_x, src_y, dest_x, dest_y, game);
        }
        print_board(game);
    }
}

int main() {
    printf("Welcome to the Wacky Chess Engine! No rules, just moves!\n");
    
    ChessGame game;
    initialize_board(&game);
    print_board(&game);
    take_input(&game);
    
    return 0;
}