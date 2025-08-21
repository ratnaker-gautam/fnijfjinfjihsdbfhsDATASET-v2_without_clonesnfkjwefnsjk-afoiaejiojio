//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE_PIECE 'W'
#define BLACK_PIECE 'B'
#define EMPTY ' '
#define KING 'K'

typedef struct {
    char piece;
    bool is_king;
} square;

typedef struct {
    square board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
    bool game_over;
} game;

// Function prototypes
void initialize_board(game *g);
void print_board(game *g);
bool is_valid_move(game *g, int row, int col, int new_row, int new_col);
void make_move(game *g, int row, int col, int new_row, int new_col);
bool is_game_over(game *g);
char get_winner(game *g);
void play_game(game *g);

int main() {
    // Create a new game
    game g;

    // Initialize the board
    initialize_board(&g);

    // Print the board
    print_board(&g);

    // Play the game
    play_game(&g);

    // Print the winner
    printf("The winner is %c\n", get_winner(&g));

    return 0;
}

void initialize_board(game *g) {
    // Set the current player to white
    g->current_player = WHITE_PIECE;

    // Set the game over flag to false
    g->game_over = false;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    g->board[i][j].piece = BLACK_PIECE;
                } else if (i > 4) {
                    g->board[i][j].piece = WHITE_PIECE;
                } else {
                    g->board[i][j].piece = EMPTY;
                }
            } else {
                g->board[i][j].piece = EMPTY;
            }
            g->board[i][j].is_king = false;
        }
    }
}

void print_board(game *g) {
    // Print the top of the board
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf(" %d", i + 1);
    }
    printf("\n");

    // Print the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                printf(" %c", g->board[i][j].piece);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

bool is_valid_move(game *g, int row, int col, int new_row, int new_col) {
    // Check if the move is within the bounds of the board
    if (new_row < 0 || new_row >= BOARD_SIZE || new_col < 0 || new_col >= BOARD_SIZE) {
        return false;
    }

    // Check if the square is empty
    if (g->board[new_row][new_col].piece != EMPTY) {
        return false;
    }

    // Check if the move is a diagonal move
    if (abs(new_row - row) != abs(new_col - col)) {
        return false;
    }

    // Check if the move is a forward move for the current player
    if (g->current_player == WHITE_PIECE && new_row < row) {
        return false;
    } else if (g->current_player == BLACK_PIECE && new_row > row) {
        return false;
    }

    // Check if the move is a jump move
    if (abs(new_row - row) == 2) {
        // Check if the square in between is occupied by the opponent's piece
        if (g->board[(row + new_row) / 2][(col + new_col) / 2].piece != g->current_player) {
            return false;
        }
    }

    // All checks passed, so the move is valid
    return true;
}

void make_move(game *g, int row, int col, int new_row, int new_col) {
    // Move the piece to the new square
    g->board[new_row][new_col].piece = g->board[row][col].piece;
    g->board[row][col].piece = EMPTY;

    // Check if the piece has become a king
    if (g->current_player == WHITE_PIECE && new_row == 0) {
        g->board[new_row][new_col].is_king = true;
    } else if (g->current_player == BLACK_PIECE && new_row == BOARD_SIZE - 1) {
        g->board[new_row][new_col].is_king = true;
    }

    // Check if the move was a jump move
    if (abs(new_row - row) == 2) {
        // Remove the opponent's piece from the board
        g->board[(row + new_row) / 2][(col + new_col) / 2].piece = EMPTY;
    }

    // Switch the current player
    g->current_player = g->current_player == WHITE_PIECE ? BLACK_PIECE : WHITE_PIECE;
}

bool is_game_over(game *g) {
    // Check if there are any valid moves for the current player
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (g->board[i][j].piece == g->current_player) {
                for (int new_row = 0; new_row < BOARD_SIZE; new_row++) {
                    for (int new_col = 0; new_col < BOARD_SIZE; new_col++) {
                        if (is_valid_move(g, i, j, new_row, new_col)) {
                            return false;
                        }
                    }
                }
            }
        }
    }

    // No valid moves, so the game is over
    return true;
}

char get_winner(game *g) {
    // Check if white has won
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (g->board[0][i].piece == WHITE_PIECE) {
            return WHITE_PIECE;
        }
    }

    // Check if black has won
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (g->board[BOARD_SIZE - 1][i].piece == BLACK_PIECE) {
            return BLACK_PIECE;
        }
    }

    // No winner yet
    return EMPTY;
}

void play_game(game *g) {
    // Print the board
    print_board(g);

    // While the game is not over
    while (!is_game_over(g)) {
        // Get the player's move
        int row, col, new_row, new_col;
        printf("Enter your move (%c): ", g->current_player);
        scanf("%d %d %d %d", &row, &col, &new_row, &new_col);

        // Check if the move is valid
        if (!is_valid_move(g, row - 1, col - 1, new_row - 1, new_col - 1)) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move
        make_move(g, row - 1, col - 1, new_row - 1, new_col - 1);

        // Print the board
        print_board(g);
    }
}