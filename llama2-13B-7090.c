//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIN_ROWS 10
#define WIN_COLS 10

// Structure to store the game board and player information
typedef struct {
    char board[WIN_ROWS][WIN_COLS];
    int player_turn;
    int score;
} game_t;

// Function to print the game board
void print_board(game_t *game) {
    int i, j;
    for (i = 0; i < WIN_ROWS; i++) {
        for (j = 0; j < WIN_COLS; j++) {
            printf("%c", game->board[i][j]);
        }
        printf("\n");
    }
}

// Function to get a move from the player
int get_move(game_t *game) {
    int row, col;
    printf("Enter row (1-%d) and column (1-%d): ", WIN_ROWS, WIN_COLS);
    scanf("%d%d", &row, &col);
    if (row < 1 || row > WIN_ROWS || col < 1 || col > WIN_COLS) {
        printf("Invalid move. Try again.\n");
        return -1;
    }
    return row * WIN_COLS + col;
}

// Function to check if a move is valid
int is_valid(game_t *game, int move) {
    int row, col;
    row = move / WIN_COLS;
    col = move % WIN_COLS;
    if (row < 0 || row >= WIN_ROWS || col < 0 || col >= WIN_COLS) {
        return 0;
    }
    if (game->board[row][col] == 'X') {
        return 0;
    }
    return 1;
}

// Function to make a move
void make_move(game_t *game, int move) {
    int row, col;
    row = move / WIN_COLS;
    col = move % WIN_COLS;
    game->board[row][col] = game->player_turn % 2 ? 'X' : 'O';
    game->player_turn++;
}

// Function to check for a win
int check_win(game_t *game) {
    int i, j;
    for (i = 0; i < WIN_ROWS; i++) {
        for (j = 0; j < WIN_COLS; j++) {
            if (game->board[i][j] == 'X') {
                if (game->board[i][j + 1] == 'X' && game->board[i][j - 1] == 'X') {
                    return 1;
                }
            }
        }
    }
    for (i = 0; i < WIN_ROWS; i++) {
        if (game->board[i][0] == 'X' && game->board[i][1] == 'X' && game->board[i][2] == 'X') {
            return 1;
        }
    }
    for (i = 0; i < WIN_ROWS; i++) {
        if (game->board[i][WIN_COLS - 1] == 'X' && game->board[i][WIN_COLS - 2] == 'X' && game->board[i][WIN_COLS - 3] == 'X') {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    game_t game = {
        .board = {
            {' ', ' ', ' '},
            {' ', ' ', ' '},
            {' ', ' ', ' '}
        },
        .player_turn = 1,
        .score = 0
    };

    while (1) {
        print_board(&game);
        int move = get_move(&game);
        if (move == -1) {
            continue;
        }
        make_move(&game, move);
        if (check_win(&game)) {
            printf("Game over! Player %c won.\n", game.player_turn % 2 ? 'X' : 'O');
            break;
        }
    }
    return 0;
}