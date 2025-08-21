//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int player; // 1 for player 1, -1 for player 2
    int winner; // 0 for no winner, 1 for player 1, -1 for player 2
} game_state;

// Initialize the game state
void init_game_state(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            state->board[i][j] = 0;
        }
    }
    state->player = 1;
    state->winner = 0;
}

// Print the game state
void print_game_state(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", state->board[i][j]);
        }
        printf("\n");
    }
    printf("Player %d's turn\n", state->player);
}

// Check if a move is valid
int is_valid_move(game_state *state, int row, int col) {
    return state->board[row][col] == 0;
}

// Make a move
void make_move(game_state *state, int row, int col) {
    state->board[row][col] = state->player;
    state->player *= -1;
}

// Check if there is a winner
int check_winner(game_state *state) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (abs(state->board[i][0]) + abs(state->board[i][1]) + abs(state->board[i][2]) == 3) {
            return state->board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (abs(state->board[0][j]) + abs(state->board[1][j]) + abs(state->board[2][j]) == 3) {
            return state->board[0][j];
        }
    }

    // Check diagonals
    if (abs(state->board[0][0]) + abs(state->board[1][1]) + abs(state->board[2][2]) == 3) {
        return state->board[0][0];
    }
    if (abs(state->board[0][2]) + abs(state->board[1][1]) + abs(state->board[2][0]) == 3) {
        return state->board[0][2];
    }

    return 0;
}

// Get the best move for the AI
int get_best_move(game_state *state) {
    // Create a list of all possible moves
    int possible_moves[BOARD_SIZE * BOARD_SIZE];
    int num_possible_moves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_valid_move(state, i, j)) {
                possible_moves[num_possible_moves++] = i * BOARD_SIZE + j;
            }
        }
    }

    // Evaluate each move and choose the best one
    int best_move = -1;
    int best_score = -1000000;
    for (int i = 0; i < num_possible_moves; i++) {
        int move = possible_moves[i];
        int row = move / BOARD_SIZE;
        int col = move % BOARD_SIZE;

        // Make the move
        make_move(state, row, col);

        // Check if the move results in a win
        int score = check_winner(state);

        // Undo the move
        state->board[row][col] = 0;
        state->player *= -1;

        // Update the best move if the score is better
        if (score > best_score) {
            best_move = move;
            best_score = score;
        }
    }

    return best_move;
}

int main() {
    // Initialize the game state
    game_state state;
    init_game_state(&state);

    // Play the game
    while (state.winner == 0) {
        // Print the game state
        print_game_state(&state);

        // Get the player's move
        int row, col;
        printf("Enter row and column: ");
        scanf("%d %d", &row, &col);

        // Check if the move is valid
        while (!is_valid_move(&state, row, col)) {
            printf("Invalid move. Enter row and column: ");
            scanf("%d %d", &row, &col);
        }

        // Make the move
        make_move(&state, row, col);

        // Check if the player has won
        state.winner = check_winner(&state);

        // Get the AI's move
        if (state.winner == 0) {
            int move = get_best_move(&state);
            int row = move / BOARD_SIZE;
            int col = move % BOARD_SIZE;
            make_move(&state, row, col);

            // Check if the AI has won
            state.winner = check_winner(&state);
        }
    }

    // Print the final game state
    print_game_state(&state);

    // Declare the winner
    if (state.winner == 1) {
        printf("Player 1 wins!\n");
    } else if (state.winner == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}