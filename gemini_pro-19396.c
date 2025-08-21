//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: safe
#include <stdbool.h>
#include <stdio.h>

#define BOARD_SIZE 3

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    bool is_x_turn;
} Game;

Game game;

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game.board[i][j] == 0 ? ' ' : game.board[i][j] == 1 ? 'X' : 'O');
        }
        printf("\n");
    }
}

bool is_valid_move(int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && game.board[row][col] == 0;
}

bool is_game_over() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game.board[i][0] != 0 && game.board[i][0] == game.board[i][1] && game.board[i][1] == game.board[i][2]) {
            return true;
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game.board[0][i] != 0 && game.board[0][i] == game.board[1][i] && game.board[1][i] == game.board[2][i]) {
            return true;
        }
    }

    // Check diagonals
    if (game.board[0][0] != 0 && game.board[0][0] == game.board[1][1] && game.board[1][1] == game.board[2][2]) {
        return true;
    }
    if (game.board[0][2] != 0 && game.board[0][2] == game.board[1][1] && game.board[1][1] == game.board[2][0]) {
        return true;
    }

    // Check if there are any empty cells
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game.board[i][j] == 0) {
                return false;
            }
        }
    }

    return true;
}

int evaluate_board() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game.board[i][0] != 0 && game.board[i][0] == game.board[i][1] && game.board[i][1] == game.board[i][2]) {
            return game.board[i][0] * 10;
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game.board[0][i] != 0 && game.board[0][i] == game.board[1][i] && game.board[1][i] == game.board[2][i]) {
            return game.board[0][i] * 10;
        }
    }

    // Check diagonals
    if (game.board[0][0] != 0 && game.board[0][0] == game.board[1][1] && game.board[1][1] == game.board[2][2]) {
        return game.board[0][0] * 10;
    }
    if (game.board[0][2] != 0 && game.board[0][2] == game.board[1][1] && game.board[1][1] == game.board[2][0]) {
        return game.board[0][2] * 10;
    }

    return 0;
}

int minimax(int depth, bool is_maximizing) {
    int best_score;
    if (is_maximizing) {
        best_score = -1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (is_valid_move(i, j)) {
                    game.board[i][j] = 1;
                    int score = minimax(depth + 1, false);
                    game.board[i][j] = 0;
                    if (score > best_score) {
                        best_score = score;
                    }
                }
            }
        }
    } else {
        best_score = 1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (is_valid_move(i, j)) {
                    game.board[i][j] = -1;
                    int score = minimax(depth + 1, true);
                    game.board[i][j] = 0;
                    if (score < best_score) {
                        best_score = score;
                    }
                }
            }
        }
    }

    return best_score;
}

void make_best_move() {
    int best_move_row = -1;
    int best_move_col = -1;
    int best_score = -1000;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_valid_move(i, j)) {
                game.board[i][j] = 1;
                int score = minimax(0, false);
                game.board[i][j] = 0;
                if (score > best_score) {
                    best_score = score;
                    best_move_row = i;
                    best_move_col = j;
                }
            }
        }
    }

    game.board[best_move_row][best_move_col] = 1;
}

int main() {
    // Initialize the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game.board[i][j] = 0;
        }
    }

    game.is_x_turn = true;

    // Game loop
    while (!is_game_over()) {
        // Print the game board
        print_board();

        // Get the player's move
        int row, col;
        printf("Enter your move (row, col): ");
        scanf("%d %d", &row, &col);

        // Validate the player's move
        while (!is_valid_move(row, col)) {
            printf("Invalid move. Please enter a valid move (row, col): ");
            scanf("%d %d", &row, &col);
        }

        // Make the player's move
        game.board[row][col] = 1;

        // Check if the player has won
        if (is_game_over()) {
            print_board();
            printf("You win!\n");
            break;
        }

        // Make the AI's move
        make_best_move();

        // Check if the AI has won
        if (is_game_over()) {
            print_board();
            printf("AI wins!\n");
            break;
        }

        // Change the turn
        game.is_x_turn = !game.is_x_turn;
    }

    // Print the final game board
    print_board();

    return 0;
}