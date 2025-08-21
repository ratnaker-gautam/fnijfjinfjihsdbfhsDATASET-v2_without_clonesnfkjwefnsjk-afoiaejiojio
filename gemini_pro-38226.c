//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the size of the board
#define BOARD_SIZE 3

// Define the different states of a cell
#define EMPTY 0
#define X 1
#define O 2

// Define the different outcomes of a game
#define DRAW 0
#define X_WINS 1
#define O_WINS 2

// Define the board
int board[BOARD_SIZE][BOARD_SIZE];

// Initialize the board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

// Print the board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case X:
                    printf("X");
                    break;
                case O:
                    printf("O");
                    break;
            }
        }
        printf("\n");
    }
}

// Check if the game is over
int check_game_over() {
    // Check if there is a winner
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    // Check if there is a diagonal winner
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    // Check if there is a draw
    int empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                empty_cells++;
            }
        }
    }
    if (empty_cells == 0) {
        return DRAW;
    }

    // The game is not over yet
    return -1;
}

// Get the best move for the AI
int get_best_move(int depth, int player) {
    // Get the current state of the board
    int game_state = check_game_over();

    // If the game is over, return the outcome
    if (game_state != -1) {
        return game_state;
    }

    // Get all the possible moves for the current player
    int possible_moves[BOARD_SIZE * BOARD_SIZE];
    int num_possible_moves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                possible_moves[num_possible_moves++] = i * BOARD_SIZE + j;
            }
        }
    }

    // Evaluate each possible move and choose the best one
    int best_score = -1000;
    int best_move = -1;
    for (int i = 0; i < num_possible_moves; i++) {
        // Make the move
        int move = possible_moves[i];
        board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

        // Recursively call the get_best_move function to evaluate the move
        int score = -get_best_move(depth + 1, 3 - player);

        // Undo the move
        board[move / BOARD_SIZE][move % BOARD_SIZE] = EMPTY;

        // Update the best score and move if necessary
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// Play a game of Tic-Tac-Toe
void play_game() {
    // Initialize the board
    init_board();

    // Print the board
    print_board();

    // Get the first move from the player
    int move;
    printf("Enter your move (1-9): ");
    scanf("%d", &move);

    // Place the move on the board
    board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] = X;

    // Print the board
    print_board();

    // Get the best move for the AI
    int best_move = get_best_move(0, O);

    // Place the move on the board
    board[best_move / BOARD_SIZE][best_move % BOARD_SIZE] = O;

    // Print the board
    print_board();

    // Check if the game is over
    int game_state = check_game_over();

    // Print the outcome of the game
    switch (game_state) {
        case DRAW:
            printf("Draw!\n");
            break;
        case X_WINS:
            printf("You win!\n");
            break;
        case O_WINS:
            printf("AI wins!\n");
            break;
    }
}

int main() {
    // Play the game
    play_game();

    return 0;
}