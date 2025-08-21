//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: introspective
#include <stdio.h>
#include <stdbool.h>

#define SIZE 3

// Structure to represent the game state
typedef struct {
    char board[SIZE][SIZE];
    char player, ai;
} Game;

// Function declarations
void initialize_game(Game *game);
void print_board(Game *game);
bool is_winner(Game *game, char player);
bool is_full(Game *game);
void player_move(Game *game);
void ai_move(Game *game);
int minimax(Game *game, int depth, bool is_maximizing);
int find_best_move(Game *game);

// Initialize the game
void initialize_game(Game *game) {
    // Emptying the board for the new game
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            game->board[row][col] = ' ';
        }
    }
    game->player = 'X'; // Player is always X
    game->ai = 'O';     // AI is always O
}

// Print the current game board
void print_board(Game *game) {
    printf("\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf(" %c ", game->board[row][col]);
            if (col < SIZE - 1) printf("|");
        }
        printf("\n");
        if (row < SIZE - 1) printf("---|---|---\n");
    }
    printf("\n");
}

// Check for a winner
bool is_winner(Game *game, char player) {
    for (int i = 0; i < SIZE; i++) {
        // Check rows and columns
        if ((game->board[i][0] == player && game->board[i][1] == player && game->board[i][2] == player) ||
            (game->board[0][i] == player && game->board[1][i] == player && game->board[2][i] == player)) {
            return true;
        }
    }
    // Check diagonals
    return (game->board[0][0] == player && game->board[1][1] == player && game->board[2][2] == player) ||
           (game->board[0][2] == player && game->board[1][1] == player && game->board[2][0] == player);
}

// Check if the board is full
bool is_full(Game *game) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (game->board[row][col] == ' ') {
                return false;
            }
        }
    }
    return true;
}

// Player's move
void player_move(Game *game) {
    int row, col;
    do {
        printf("Enter your move (row and column: 0, 1, or 2): ");
        scanf("%d %d", &row, &col);
    } while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || game->board[row][col] != ' ');

    game->board[row][col] = game->player;
}

// AI's move using minimax algorithm
void ai_move(Game *game) {
    int best_move = find_best_move(game);
    int row = best_move / SIZE;
    int col = best_move % SIZE;
    game->board[row][col] = game->ai;
}

// Minimax algorithm to determine the best move for AI
int minimax(Game *game, int depth, bool is_maximizing) {
    if (is_winner(game, game->ai)) return 10 - depth;
    if (is_winner(game, game->player)) return depth - 10;
    if (is_full(game)) return 0;

    if (is_maximizing) {
        int best_score = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] == ' ') {
                    game->board[i][j] = game->ai;
                    int score = minimax(game, depth + 1, false);
                    game->board[i][j] = ' ';
                    best_score = (score > best_score) ? score : best_score;
                }
            }
        }
        return best_score;
    } else {
        int best_score = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] == ' ') {
                    game->board[i][j] = game->player;
                    int score = minimax(game, depth + 1, true);
                    game->board[i][j] = ' ';
                    best_score = (score < best_score) ? score : best_score;
                }
            }
        }
        return best_score;
    }
}

// Finding the best move for the AI
int find_best_move(Game *game) {
    int best_val = -1000;
    int move = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == ' ') {
                game->board[i][j] = game->ai;
                int move_val = minimax(game, 0, false);
                game->board[i][j] = ' ';
                if (move_val > best_val) {
                    move = i * SIZE + j;
                    best_val = move_val;
                }
            }
        }
    }
    return move;
}

// Main function to run the game
int main() {
    Game game;
    initialize_game(&game);

    while (true) {
        print_board(&game);
        if (is_winner(&game, game.ai)) {
            printf("AI wins!\n");
            break;
        }
        if (is_full(&game)) {
            printf("It's a draw!\n");
            break;
        }
        player_move(&game);
        if (is_winner(&game, game.player)) {
            print_board(&game);
            printf("You win!\n");
            break;
        }
        if (is_full(&game)) {
            printf("It's a draw!\n");
            break;
        }
        ai_move(&game);
    }

    return 0;
}