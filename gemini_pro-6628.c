//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define BOARD_SIZE 3

// Define the player symbols
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

// Define the game states
#define STATE_PLAYING 0
#define STATE_DRAW 1
#define STATE_WIN 2

// Define the winning combinations
int winning_combinations[8][3] = {
    {0, 1, 2},
    {3, 4, 5},
    {6, 7, 8},
    {0, 3, 6},
    {1, 4, 7},
    {2, 5, 8},
    {0, 4, 8},
    {2, 4, 6}
};

// Define the AI difficulty levels
#define DIFFICULTY_EASY 0
#define DIFFICULTY_MEDIUM 1
#define DIFFICULTY_HARD 2

// Declare the game board
char board[BOARD_SIZE * BOARD_SIZE];

// Declare the game state
int game_state;

// Initialize the game board
void init_board() {
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        board[i] = EMPTY;
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i * BOARD_SIZE + j]);
        }
        printf("\n");
    }
}

// Check if a player has won
int check_win(char player) {
    for (int i = 0; i < 8; i++) {
        if (board[winning_combinations[i][0]] == player && board[winning_combinations[i][1]] == player && board[winning_combinations[i][2]] == player) {
            return 1;
        }
    }
    return 0;
}

// Check if the game is a draw
int check_draw() {
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        if (board[i] == EMPTY) {
            return 0;
        }
    }
    return 1;
}

// Get the AI's move
int get_ai_move(int difficulty) {
    int best_move = -1;
    int best_score = -10000;

    // Iterate over all possible moves
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        // Check if the move is valid
        if (board[i] == EMPTY) {
            // Make the move
            board[i] = PLAYER_O;

            // Evaluate the move
            int score = minimax(difficulty, 0, -10000, 10000);

            // Undo the move
            board[i] = EMPTY;

            // Update the best move and score
            if (score > best_score) {
                best_move = i;
                best_score = score;
            }
        }
    }

    return best_move;
}

// Minimax algorithm
int minimax(int difficulty, int depth, int alpha, int beta) {
    // Check if the game is over
    if (check_win(PLAYER_X)) {
        return -10 + depth;
    } else if (check_win(PLAYER_O)) {
        return 10 - depth;
    } else if (check_draw()) {
        return 0;
    }

    // Get the best move for the current player
    int best_move = -1;
    int best_score = -10000;

    // Iterate over all possible moves
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        // Check if the move is valid
        if (board[i] == EMPTY) {
            // Make the move
            board[i] = (depth % 2 == 0) ? PLAYER_X : PLAYER_O;

            // Evaluate the move
            int score = minimax(difficulty, depth + 1, alpha, beta);

            // Undo the move
            board[i] = EMPTY;

            // Update the best move and score
            if ((depth % 2 == 0 && score > best_score) || (depth % 2 == 1 && score < best_score)) {
                best_move = i;
                best_score = score;
            }

            // Alpha-beta pruning
            if (depth % 2 == 0) {  // Maximizing player
                alpha = fmax(alpha, best_score);
                if (beta <= alpha) {
                    break;
                }
            } else {  // Minimizing player
                beta = fmin(beta, best_score);
                if (beta <= alpha) {
                    break;
                }
            }
        }
    }

    return best_score;
}

// Get the player's move
int get_player_move() {
    int move;

    do {
        printf("Enter your move (1-9): ");
        scanf("%d", &move);
    } while (move < 1 || move > 9 || board[move - 1] != EMPTY);

    return move - 1;
}

// Main game loop
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game board
    init_board();

    // Set the game state to playing
    game_state = STATE_PLAYING;

    // Get the AI difficulty level
    int difficulty;

    do {
        printf("Enter the AI difficulty level (0-2): ");
        scanf("%d", &difficulty);
    } while (difficulty < DIFFICULTY_EASY || difficulty > DIFFICULTY_HARD);

    // Main game loop
    while (game_state == STATE_PLAYING) {
        // Print the game board
        print_board();

        // Get the player's move
        int move = get_player_move();

        // Place the player's move on the board
        board[move] = PLAYER_X;

        // Check if the player has won
        if (check_win(PLAYER_X)) {
            game_state = STATE_WIN;
            printf("You win!\n");
            break;
        } else if (check_draw()) {
            game_state = STATE_DRAW;
            printf("Draw!\n");
            break;
        }

        // Get the AI's move
        move = get_ai_move(difficulty);

        // Place the AI's move on the board
        board[move] = PLAYER_O;

        // Check if the AI has won
        if (check_win(PLAYER_O)) {
            game_state = STATE_WIN;
            printf("AI wins!\n");
            break;
        } else if (check_draw()) {
            game_state = STATE_DRAW;
            printf("Draw!\n");
            break;
        }
    }

    // Print the final game board
    print_board();

    return 0;
}