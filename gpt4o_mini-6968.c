//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} Game;

void initialize_board(Game *game) {
    const char initial_board[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    
    memcpy(game->board, initial_board, sizeof(initial_board));
    game->turn = WHITE;
}

void print_board(const Game *game) {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int is_valid_move(char piece, int start_x, int start_y, int end_x, int end_y, const Game *game) {
    if (game->board[end_x][end_y] == EMPTY || 
        (game->turn == WHITE && islower(game->board[end_x][end_y])) || 
        (game->turn == BLACK && isupper(game->board[end_x][end_y]))) {
        
        // Simple movement validation (no check/checkmate considerations)
        switch (piece) {
            case 'P':
                return (start_x - end_x == 1 && start_y == end_y) || 
                       (start_x == 6 && start_x - end_x == 2 && start_y == end_y);
            case 'p':
                return (end_x - start_x == 1 && start_y == end_y) || 
                       (start_x == 1 && end_x - start_x == 2 && start_y == end_y);
            case 'R':
            case 'r':
                return start_x == end_x || start_y == end_y; 
            case 'N':
            case 'n':
                return (abs(start_x - end_x) == 2 && abs(start_y - end_y) == 1) ||
                       (abs(start_x - end_x) == 1 && abs(start_y - end_y) == 2);
            case 'B':
            case 'b':
                return abs(start_x - end_x) == abs(start_y - end_y);
            case 'Q':
            case 'q':
                return (start_x == end_x || start_y == end_y || 
                        abs(start_x - end_x) == abs(start_y - end_y));
            case 'K':
            case 'k':
                return abs(start_x - end_x) <= 1 && abs(start_y - end_y) <= 1;
            default:
                return 0; // Invalid piece
        }
    }
    return 0; // Invalid move
}

void make_move(Game *game, int start_x, int start_y, int end_x, int end_y) {
    game->board[end_x][end_y] = game->board[start_x][start_y];
    game->board[start_x][start_y] = ' ';
    game->turn *= -1; // Switch turn
}

int main() {
    Game game;
    char command[10];
    int start_x, start_y, end_x, end_y;

    initialize_board(&game);

    while (1) {
        print_board(&game);
        printf("Player %s, enter your move (e.g., e2 e4): ", game.turn == WHITE ? "White" : "Black");
        fgets(command, sizeof(command), stdin);
        
        if (sscanf(command, "%c%d %c%d", &start_y, &start_x, &end_y, &end_x) != 4) {
            printf("Invalid input. Format: <start_col><start_row> <end_col><end_row>\n");
            continue;
        }

        start_x = BOARD_SIZE - start_x; // Convert to zero-index
        end_x = BOARD_SIZE - end_x;     // Convert to zero-index
        start_y = start_y - 'a';        // Convert column 'a' to index 0
        end_y = end_y - 'a';            // Convert column 'a' to index 0

        if (is_valid_move(game.board[start_x][start_y], start_x, start_y, end_x, end_y, &game)) {
            make_move(&game, start_x, start_y, end_x, end_y);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    return 0;
}