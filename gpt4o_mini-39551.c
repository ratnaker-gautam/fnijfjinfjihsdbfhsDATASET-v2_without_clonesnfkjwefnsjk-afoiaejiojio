//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char player_turn;
} GameState;

// Function prototypes
void initialize_board(GameState *game);
void print_board(const GameState *game);
int move_piece(GameState *game, int from_row, int from_col, int to_row, int to_col);
void ai_move(GameState *game);
int is_valid_move(const GameState *game, int from_row, int from_col, int to_row, int to_col);
int is_within_bounds(int row, int col);
void get_random_move(GameState *game, int *from_row, int *from_col, int *to_row, int *to_col);

int main() {
    GameState game;
    initialize_board(&game);
    
    while (1) {
        print_board(&game);
        if (game.player_turn == 'P') {
            int from_row, from_col, to_row, to_col;
            printf("Enter your move (from_row from_col to_row to_col): ");
            scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);
            if (move_piece(&game, from_row, from_col, to_row, to_col) == 0) {
                printf("Move not valid. Try again.\n");
            }
        } else {
            ai_move(&game);
        }
    }
    return 0;
}

void initialize_board(GameState *game) {
    // Setting the board to empty
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    // Simple starting position
    game->board[0][0] = 'R'; // Rook
    game->board[0][1] = 'N'; // Knight
    game->board[0][2] = 'B'; // Bishop
    game->board[0][3] = 'Q'; // Queen
    game->board[0][4] = 'K'; // King
    game->board[0][5] = 'B'; // Bishop
    game->board[0][6] = 'N'; // Knight
    game->board[0][7] = 'R'; // Rook
    
    for (int j = 0; j < BOARD_SIZE; j++) {
        game->board[1][j] = 'P'; // Pawns
    }

    game->player_turn = 'P'; // Player starts first
}

void print_board(const GameState *game) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("Next turn: %c\n", game->player_turn);
}

int move_piece(GameState *game, int from_row, int from_col, int to_row, int to_col) {
    if (is_valid_move(game, from_row, from_col, to_row, to_col)) {
        game->board[to_row][to_col] = game->board[from_row][from_col];
        game->board[from_row][from_col] = EMPTY;
        game->player_turn = (game->player_turn == 'P') ? 'C' : 'P'; // Switch turn
        return 1;
    }
    return 0;
}

void ai_move(GameState *game) {
    int from_row, from_col, to_row, to_col;
    get_random_move(game, &from_row, &from_col, &to_row, &to_col);
    move_piece(game, from_row, from_col, to_row, to_col);
}

int is_valid_move(const GameState *game, int from_row, int from_col, int to_row, int to_col) {
    if (!is_within_bounds(from_row, from_col) || !is_within_bounds(to_row, to_col)) {
        return 0;
    }
    // Basic move validation
    if (game->board[from_row][from_col] == EMPTY) {
        return 0; // no piece to move
    }
    return 1; // Allow all moves for simplicity
}

int is_within_bounds(int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

void get_random_move(GameState *game, int *from_row, int *from_col, int *to_row, int *to_col) {
    srand(time(NULL));
    do {
        *from_row = rand() % BOARD_SIZE;
        *from_col = rand() % BOARD_SIZE;
        *to_row   = rand() % BOARD_SIZE;
        *to_col   = rand() % BOARD_SIZE;
    } while (!is_valid_move(game, *from_row, *from_col, *to_row, *to_col));
}