//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

// Define the size of the board
#define BOARD_SIZE 8
// Define the number of rows and columns in the board
#define ROWS 4
#define COLS 2

// Define the pieces and their movement rules
enum Piece {
    KING,
    PAWN
};

enum Move {
    NORTH,
    NORTH_EAST,
    EAST,
    SOUTH_EAST,
    SOUTH,
    SOUTH_WEST,
    WEST,
    NORTH_WEST
};

// Define the board structure
typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int pieces[ROWS][COLS];
    int current_player;
    bool game_over;
} Board;

// Function to print the board
void print_board(const Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to parse a move string
int parse_move(const char *move) {
    if (strcmp(move, "NORTH") == 0) {
        return NORTH;
    } else if (strcmp(move, "NORTH_EAST") == 0) {
        return NORTH_EAST;
    } else if (strcmp(move, "EAST") == 0) {
        return EAST;
    } else if (strcmp(move, "SOUTH_EAST") == 0) {
        return SOUTH_EAST;
    } else if (strcmp(move, "SOUTH") == 0) {
        return SOUTH;
    } else if (strcmp(move, "SOUTH_WEST") == 0) {
        return SOUTH_WEST;
    } else if (strcmp(move, "WEST") == 0) {
        return WEST;
    } else if (strcmp(move, "NORTH_WEST") == 0) {
        return NORTH_WEST;
    } else {
        return -1;
    }
}

// Function to check if a move is valid
bool is_valid_move(const Board *board, int row, int col, int move) {
    switch (move) {
        case NORTH:
            return row > 0 && board->board[row - 1][col] == '.';
        case NORTH_EAST:
            return row > 0 && col < COLS - 1 && board->board[row - 1][col + 1] == '.';
        case EAST:
            return col < COLS - 1 && board->board[row][col + 1] == '.';
        case SOUTH_EAST:
            return row < ROWS - 1 && col < COLS - 1 && board->board[row + 1][col + 1] == '.';
        case SOUTH:
            return row < ROWS - 1 && board->board[row + 1][col] == '.';
        case SOUTH_WEST:
            return row < ROWS - 1 && col > 0 && board->board[row + 1][col - 1] == '.';
        case WEST:
            return col > 0 && board->board[row][col - 1] == '.';
        case NORTH_WEST:
            return row > 0 && col > 0 && board->board[row - 1][col - 1] == '.';
    }
    return false;
}

// Function to make a move
void make_move(Board *board, int row, int col, int move) {
    if (is_valid_move(board, row, col, move)) {
        board->pieces[row][col] = board->current_player;
        board->board[row][col] = '.';
        board->board[row - 1][col] = board->board[row][col];
        board->board[row][col + 1] = board->board[row][col];
        board->board[row + 1][col + 1] = board->board[row][col];
        board->board[row + 1][col - 1] = board->board[row][col];
        board->board[row - 1][col - 1] = board->board[row][col];
        board->current_player = (board->current_player + 1) % 2;
    }
}

// Function to check if a player has won
bool has_won(const Board *board) {
    int rows[ROWS], cols[COLS];
    for (int i = 0; i < ROWS; i++) {
        rows[i] = 0;
        for (int j = 0; j < COLS; j++) {
            if (board->pieces[i][j] == 1) {
                rows[i]++;
            }
        }
        if (rows[i] == COLS) {
            return true;
        }
    }
    for (int i = 0; i < COLS; i++) {
        cols[i] = 0;
        for (int j = 0; j < ROWS; j++) {
            if (board->pieces[j][i] == 1) {
                cols[i]++;
            }
        }
        if (cols[i] == ROWS) {
            return true;
        }
    }
    return false;
}

// Function to check if the game is over
bool game_over(const Board *board) {
    return has_won(board) || board->game_over;
}

// Function to check if a player can move
bool can_move(const Board *board, int player) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board->pieces[i][j] == player) {
                for (int k = 0; k < 8; k++) {
                    int row = i + k;
                    int col = j + k;
                    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
                        if (is_valid_move(board, row, col, k)) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Function to switch players
void switch_player(Board *board) {
    board->current_player = (board->current_player + 1) % 2;
}

// Function to check for a draw
bool is_draw(const Board *board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board->pieces[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}

// Function to check for a win
bool is_win(const Board *board, int player) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board->pieces[i][j] == player) {
                return true;
            }
        }
    }
    return false;
}

// Function to print the game status
void print_status(const Board *board) {
    printf("Current player: %d\n", board->current_player);
    printf("Game over: %s\n", game_over(board)? "True" : "False");
    if (game_over(board)) {
        if (is_win(board, board->current_player)) {
            printf("Player %d has won!\n", board->current_player);
        } else {
            printf("It's a draw!\n");
        }
    } else {
        printf("Can move: %s\n", can_move(board, board->current_player)? "True" : "False");
    }
}

// Function to start the game
void start_game(Board *board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board->pieces[i][j] = 0;
        }
    }
    board->current_player = 1;
    board->game_over = false;
    print_status(board);
}

// Function to play a move
void play_move(Board *board, int move) {
    if (can_move(board, board->current_player)) {
        int row, col;
        switch (move) {
            case NORTH:
                row = 0;
                col = 1;
                break;
            case NORTH_EAST:
                row = 0;
                col = 2;
                break;
            case EAST:
                row = 1;
                col = 1;
                break;
            case SOUTH_EAST:
                row = 2;
                col = 1;
                break;
            case SOUTH:
                row = 2;
                col = 0;
                break;
            case SOUTH_WEST:
                row = 2;
                col = 3;
                break;
            case WEST:
                row = 1;
                col = 0;
                break;
            case NORTH_WEST:
                row = 0;
                col = 3;
                break;
        }
        make_move(board, row, col, move);
        print_status(board);
    } else {
        printf("No move available!\n");
    }
}

// Main function
int main() {
    Board board;
    start_game(&board);
    while (!game_over(&board)) {
        printf("Enter a move (NORTH, NORTH_EAST, EAST, SOUTH_EAST, SOUTH, SOUTH_WEST, WEST, NORTH_WEST): ");
        int move;
        scanf("%d", &move);
        play_move(&board, move);
    }
    return 0;
}