//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: relaxed
#include <stdio.h>

// Game board dimensions
#define BOARD_SIZE 3

// Game board
char board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

// Print the game board
void print_board() {
    printf("   |   |   \n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c |", board[i][j]);
        }
        printf("\n");
        printf("   |   |   \n");
    }
}

// Check if a move is valid
int is_valid_move(int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == ' ';
}

// Make a move on the game board
void make_move(int row, int col, char player) {
    board[row][col] = player;
}

// Check if there is a winner
int check_winner() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j];
        }
    }

    // Check diagonals
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    // No winner yet
    return ' ';
}

// Minimax algorithm
int minimax(int depth, int player) {
    // Check if there is a winner
    int winner = check_winner();
    if (winner != ' ') {
        if (winner == 'X') {
            return -10;
        } else if (winner == 'O') {
            return 10;
        } else {
            return 0;
        }
    }

    // Check if there are no more moves left
    int num_empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                num_empty_cells++;
            }
        }
    }
    if (num_empty_cells == 0) {
        return 0;
    }

    // Initialize the best score
    int best_score;
    if (player == 'X') {
        best_score = -10000;
    } else {
        best_score = 10000;
    }

    // Loop through all possible moves
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Check if the move is valid
            if (is_valid_move(i, j)) {
                // Make the move
                make_move(i, j, player);

                // Recursively call minimax
                int score = minimax(depth + 1, 3 - player);

                // Undo the move
                board[i][j] = ' ';

                // Update the best score
                if (player == 'X') {
                    if (score > best_score) {
                        best_score = score;
                    }
                } else {
                    if (score < best_score) {
                        best_score = score;
                    }
                }
            }
        }
    }

    return best_score;
}

// AI move
void ai_move() {
    // Initialize the best move
    int best_move_row = -1;
    int best_move_col = -1;
    int best_score = -10000;

    // Loop through all possible moves
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Check if the move is valid
            if (is_valid_move(i, j)) {
                // Make the move
                make_move(i, j, 'O');

                // Recursively call minimax
                int score = minimax(0, 'X');

                // Undo the move
                board[i][j] = ' ';

                // Update the best move
                if (score > best_score) {
                    best_score = score;
                    best_move_row = i;
                    best_move_col = j;
                }
            }
        }
    }

    // Make the best move
    make_move(best_move_row, best_move_col, 'O');
}

// Main game loop
int main() {
    // Initialize the game board
    init_board();

    // Print the game board
    print_board();

    // Main game loop
    while (1) {
        // Get player move
        int row, col;
        printf("Enter row and column (0-2): ");
        scanf("%d %d", &row, &col);

        // Check if the move is valid
        if (!is_valid_move(row, col)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        make_move(row, col, 'X');

        // Print the game board
        print_board();

        // Check if there is a winner
        int winner = check_winner();
        if (winner != ' ') {
            if (winner == 'X') {
                printf("You win!\n");
            } else if (winner == 'O') {
                printf("AI wins!\n");
            } else {
                printf("Tie game!\n");
            }
            break;
        }

        // AI move
        ai_move();

        // Print the game board
        print_board();

        // Check if there is a winner
        winner = check_winner();
        if (winner != ' ') {
            if (winner == 'X') {
                printf("You win!\n");
            } else if (winner == 'O') {
                printf("AI wins!\n");
            } else {
                printf("Tie game!\n");
            }
            break;
        }
    }

    return 0;
}