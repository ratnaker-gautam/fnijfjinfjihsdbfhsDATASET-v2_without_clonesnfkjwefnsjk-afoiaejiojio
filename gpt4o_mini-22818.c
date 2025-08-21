//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 128

typedef enum { EMPTY, PAWN, KNIGHT, KING } Piece;
typedef enum { WHITE, BLACK, NOPLAYER } Player;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    Player turn;
} GameState;

void initialize_game(GameState* game) {
    memset(game->board, EMPTY, sizeof(game->board));
    // Setting up pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = PAWN;
        game->board[6][i] = PAWN;
    }
    // Setting up knights
    game->board[0][1] = KNIGHT;
    game->board[0][6] = KNIGHT;
    game->board[7][1] = KNIGHT;
    game->board[7][6] = KNIGHT;

    game->turn = WHITE;
}

void print_board(GameState* game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = '.';
            switch (game->board[i][j]) {
                case PAWN:
                    piece = 'P';
                    break;
                case KNIGHT:
                    piece = 'N';
                    break;
                case EMPTY:
                    piece = '.';
                    break;
                default:
                    break;
            }
            printf("%c ", piece);
        }
        printf("\n");
    }
    printf("Turn: %s\n", game->turn == WHITE ? "White" : "Black");
}

int is_valid_move(GameState* game, int start_x, int start_y, int end_x, int end_y) {
    if (start_x < 0 || start_x >= BOARD_SIZE || start_y < 0 || start_y >= BOARD_SIZE ||
        end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[start_x][start_y] == EMPTY) {
        return 0;
    }
    // Add more rules to validate moves
    return 1;
}

void execute_move(GameState* game, int start_x, int start_y, int end_x, int end_y) {
    game->board[end_x][end_y] = game->board[start_x][start_y];
    game->board[start_x][start_y] = EMPTY;
    game->turn = (game->turn == WHITE) ? BLACK : WHITE;
}

void generate_moves(GameState* game, int x, int y, int possible_moves[MAX_MOVES][4], int* move_count) {
    *move_count = 0;
    // Simple knight moves for demonstration
    if (game->board[x][y] == KNIGHT) {
        int knight_moves[8][2] = {{2, 1}, {2, -1}, {-2, 1}, {-2, -1},
                                   {1, 2}, {1, -2}, {-1, 2}, {-1, -2}};
        for (int i = 0; i < 8; i++) {
            int new_x = x + knight_moves[i][0];
            int new_y = y + knight_moves[i][1];
            if (is_valid_move(game, x, y, new_x, new_y)) {
                possible_moves[*move_count][0] = x;
                possible_moves[*move_count][1] = y;
                possible_moves[*move_count][2] = new_x;
                possible_moves[*move_count][3] = new_y;
                (*move_count)++;
            }
        }
    }
}

void ai_move(GameState* game) {
    int possible_moves[MAX_MOVES][4];
    int move_count = 0;
    // Generate all possible moves for the current player
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == (game->turn == WHITE ? KNIGHT : KNIGHT)) {
                generate_moves(game, i, j, possible_moves, &move_count);
            }
        }
    }
    // Pick the first valid move for this simple AI
    if (move_count > 0) {
        int* move = possible_moves[0];
        execute_move(game, move[0], move[1], move[2], move[3]);
    }
}

int main() {
    GameState game;
    initialize_game(&game);
    while (1) {
        print_board(&game);
        if (game.turn == WHITE) {
            int start_x, start_y, end_x, end_y;
            printf("Enter your move (start_x start_y end_x end_y): ");
            scanf("%d %d %d %d", &start_x, &start_y, &end_x, &end_y);
            if (is_valid_move(&game, start_x, start_y, end_x, end_y)) {
                execute_move(&game, start_x, start_y, end_x, end_y);
            } else {
                printf("Invalid move. Try again.\n");
            }
        } else {
            ai_move(&game);
        }
    }
    return 0;
}