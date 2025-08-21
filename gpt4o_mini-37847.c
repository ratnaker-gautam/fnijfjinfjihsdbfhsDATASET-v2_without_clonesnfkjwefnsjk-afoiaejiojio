//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'O'
#define PLAYER2 'X'
#define INVALID -1

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} GameState;

void initialize_board(GameState *game);
void print_board(const GameState *game);
int move_piece(GameState *game, int start_row, int start_col, int end_row, int end_col);
int is_valid_move(GameState *game, int start_row, int start_col, int end_row, int end_col);
int is_valid_position(int row, int col);
void switch_player(GameState *game);
int check_winner(const GameState *game);

int main() {
    GameState game;
    int start_row, start_col, end_row, end_col;

    initialize_board(&game);
    
    while (1) {
        print_board(&game);
        
        // Get user input
        printf("Player %c's turn. Enter your move (start_row start_col end_row end_col): ", game.current_player);
        scanf("%d %d %d %d", &start_row, &start_col, &end_row, &end_col);
        
        // Process the move
        if (move_piece(&game, start_row, start_col, end_row, end_col) == INVALID) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        // Check for winner
        if (check_winner(&game)) {
            print_board(&game);
            printf("Player %c wins!\n", game.current_player);
            break;
        }
        
        switch_player(&game);
    }

    return 0;
}

void initialize_board(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) 
                game->board[i][j] = PLAYER1;
            else if ((i + j) % 2 != 0 && i > 4) 
                game->board[i][j] = PLAYER2;
            else
                game->board[i][j] = EMPTY;
        }
    }
    game->current_player = PLAYER1;
}

void print_board(const GameState *game) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int move_piece(GameState *game, int start_row, int start_col, int end_row, int end_col) {
    if (!is_valid_position(start_row, start_col) || !is_valid_position(end_row, end_col))
        return INVALID;

    if (!is_valid_move(game, start_row, start_col, end_row, end_col))
        return INVALID;

    game->board[end_row][end_col] = game->board[start_row][start_col];
    game->board[start_row][start_col] = EMPTY;

    // Check if a piece is captured
    if (abs(end_row - start_row) == 2) {
        int captured_row = (start_row + end_row) / 2;
        int captured_col = (start_col + end_col) / 2;
        game->board[captured_row][captured_col] = EMPTY;
    }

    return 0;
}

int is_valid_move(GameState *game, int start_row, int start_col, int end_row, int end_col) {
    if (game->board[start_row][start_col] != game->current_player || game->board[end_row][end_col] != EMPTY)
        return 0;

    int direction = (game->current_player == PLAYER1) ? 1 : -1;

    if (end_row == start_row + direction && abs(end_col - start_col) == 1)
        return 1;  // Simple move

    if (end_row == start_row + 2 * direction && abs(end_col - start_col) == 2) {
        int mid_row = (start_row + end_row) / 2;
        int mid_col = (start_col + end_col) / 2;

        if (game->board[mid_row][mid_col] != EMPTY && game->board[mid_row][mid_col] != game->current_player)
            return 1;  // Capture move
    }
    
    return 0;
}

int is_valid_position(int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

void switch_player(GameState *game) {
    game->current_player = (game->current_player == PLAYER1) ? PLAYER2 : PLAYER1;
}

int check_winner(const GameState *game) {
    int player1_count = 0;
    int player2_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == PLAYER1)
                player1_count++;
            else if (game->board[i][j] == PLAYER2)
                player2_count++;
        }
    }

    return (player1_count == 0 || player2_count == 0);
}