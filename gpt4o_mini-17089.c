//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char turn;
} GameState;

void initialize_board(GameState* game) {
    char initial_positions[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = initial_positions[i][j];
        }
    }
    game->turn = 'w';
}

void print_board(GameState* game) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid_move(char piece, int start_x, int start_y, int end_x, int end_y) {
    if (piece == 'P') {
        return (end_x - start_x == -1 && end_y == start_y) || 
               (start_x == 6 && end_x == 4 && end_y == start_y);
    } else if (piece == 'p') {
        return (end_x - start_x == 1 && end_y == start_y) || 
               (start_x == 1 && end_x == 3 && end_y == start_y);
    } else if (piece == 'R' || piece == 'r') {
        return (start_x == end_x || start_y == end_y);
    } else if (piece == 'N' || piece == 'n') {
        return (abs(start_x - end_x) == 2 && abs(start_y - end_y) == 1) ||
               (abs(start_x - end_x) == 1 && abs(start_y - end_y) == 2);
    } else if (piece == 'B' || piece == 'b') {
        return (abs(start_x - end_x) == abs(start_y - end_y));
    } else if (piece == 'Q' || piece == 'q') {
        return (start_x == end_x || start_y == end_y || 
                abs(start_x - end_x) == abs(start_y - end_y));
    } else if (piece == 'K' || piece == 'k') {
        return (abs(start_x - end_x) <= 1 && abs(start_y - end_y) <= 1);
    }

    return 0;
}

void make_move(GameState* game, int start_x, int start_y, int end_x, int end_y) {
    game->board[end_x][end_y] = game->board[start_x][start_y];
    game->board[start_x][start_y] = ' ';
    game->turn = (game->turn == 'w') ? 'b' : 'w';
}

int main() {
    GameState game;
    initialize_board(&game);
    
    while (1) {
        print_board(&game);
        
        int start_x, start_y, end_x, end_y;
        char start_col, end_col;
        printf("Enter move (e.g., e2 e4): ");
        scanf(" %c%d %c%d", &start_col, &start_x, &end_col, &end_y);

        start_x = 8 - start_x; // Convert to array index
        end_x = 8 - end_y;
        start_y = start_col - 'a';
        end_y = end_col - 'a';

        if (start_x < 0 || start_x >= BOARD_SIZE || start_y < 0 ||
            start_y >= BOARD_SIZE || end_x < 0 || end_x >= BOARD_SIZE || 
            end_y < 0 || end_y >= BOARD_SIZE) {
            printf("Move is out of bounds!\n");
            continue;
        }

        char piece = game.board[start_x][start_y];
        if (piece == ' ' || (game.turn == 'w' && piece >= 'a') || 
            (game.turn == 'b' && piece <= 'Z')) {
            printf("Invalid move!\n");
            continue;
        }

        if (is_valid_move(piece, start_x, start_y, end_x, end_y)) {
            make_move(&game, start_x, start_y, end_x, end_y);
        } else {
            printf("Invalid move for the piece!\n");
        }
    }

    return 0;
}