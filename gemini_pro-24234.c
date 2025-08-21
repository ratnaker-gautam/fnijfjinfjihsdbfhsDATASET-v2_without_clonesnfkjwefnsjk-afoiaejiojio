//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

// Board representation
char board[BOARD_SIZE][BOARD_SIZE];
// Player turn
int player_turn = 1;

// Initialize the board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else {
                if (i < 3) {
                    board[i][j] = 'W';
                } else if (i >= 5) {
                    board[i][j] = 'B';
                } else {
                    board[i][j] = ' ';
                }
            }
        }
    }
}

// Display the board
void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Get player input
void get_input(int *row, int *col) {
    char input[3];
    printf("Enter your move (e.g. a3): ");
    scanf("%s", input);
    *row = input[1] - '1';
    *col = input[0] - 'a';
}

// Check if a move is valid
int is_valid_move(int row, int col) {
    // Check if the position is within the board
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return 0;
    }
    // Check if the position is empty
    if (board[row][col] != ' ') {
        return 0;
    }
    // Check if the player is trying to move their own piece
    if (player_turn == 1 && board[row - 1][col - 1] != 'W') {
        return 0;
    }
    if (player_turn == 2 && board[row - 1][col - 1] != 'B') {
        return 0;
    }
    return 1;
}

// Make a move
void make_move(int row, int col) {
    // Place the player's piece on the board
    board[row][col] = player_turn == 1 ? 'W' : 'B';
    // Check if the player has captured an opponent's piece
    if (abs(row - (row - 1)) == 2 && abs(col - (col - 1)) == 2) {
        int captured_row = (row + row - 1) / 2;
        int captured_col = (col + col - 1) / 2;
        board[captured_row][captured_col] = ' ';
    }
    // Switch player turns
    player_turn = 3 - player_turn;
}

// Check if the game is over
int is_game_over() {
    // Check if there are no more valid moves for either player
    int no_valid_moves = 1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_valid_move(i, j)) {
                no_valid_moves = 0;
                break;
            }
        }
    }
    return no_valid_moves;
}

// Get the winner
int get_winner() {
    int white_pieces = 0;
    int black_pieces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'W') {
                white_pieces++;
            } else if (board[i][j] == 'B') {
                black_pieces++;
            }
        }
    }
    if (white_pieces > black_pieces) {
        return 1;
    } else if (black_pieces > white_pieces) {
        return 2;
    } else {
        return 0;
    }
}

int main() {
    // Initialize the board
    init_board();

    // Game loop
    while (!is_game_over()) {
        // Display the board
        print_board();

        // Get player input
        int row, col;
        get_input(&row, &col);

        // Check if the move is valid
        if (!is_valid_move(row, col)) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move
        make_move(row, col);
    }

    // Display the final board
    print_board();

    // Get the winner
    int winner = get_winner();
    if (winner == 0) {
        printf("Draw!\n");
    } else {
        printf("Player %d wins!\n", winner);
    }

    return 0;
}