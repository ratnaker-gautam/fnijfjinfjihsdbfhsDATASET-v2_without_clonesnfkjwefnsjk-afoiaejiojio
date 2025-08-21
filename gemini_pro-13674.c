//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char player;
    int depth;
} GameState;

GameState new_game() {
    GameState game;
    
    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game.board[i][j] = EMPTY;
        }
    }
    
    // Set the first player
    game.player = PLAYER_X;
    
    // Set the depth to 0
    game.depth = 0;
    
    return game;
}

void print_board(GameState game) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game.board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int check_winner(GameState game) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game.board[i][0] != EMPTY && game.board[i][0] == game.board[i][1] && game.board[i][1] == game.board[i][2]) {
            return game.board[i][0];
        }
    }
    
    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game.board[0][i] != EMPTY && game.board[0][i] == game.board[1][i] && game.board[1][i] == game.board[2][i]) {
            return game.board[0][i];
        }
    }
    
    // Check diagonals
    if (game.board[0][0] != EMPTY && game.board[0][0] == game.board[1][1] && game.board[1][1] == game.board[2][2]) {
        return game.board[0][0];
    }
    if (game.board[0][2] != EMPTY && game.board[0][2] == game.board[1][1] && game.board[1][1] == game.board[2][0]) {
        return game.board[0][2];
    }
    
    // No winner yet
    return EMPTY;
}

int minimax(GameState game, int depth, int alpha, int beta) {
    // Check if the game is over
    int winner = check_winner(game);
    if (winner != EMPTY) {
        if (winner == PLAYER_X) {
            return -10;
        } else if (winner == PLAYER_O) {
            return 10;
        } else {
            return 0;
        }
    }
    
    // Check if we have reached the maximum depth
    if (depth == 0) {
        return 0;
    }
    
    // Initialize the best score
    int best_score;
    if (game.player == PLAYER_X) {
        best_score = -10000;
    } else {
        best_score = 10000;
    }
    
    // Try all possible moves
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game.board[i][j] == EMPTY) {
                // Make the move
                game.board[i][j] = game.player;
                
                // Switch players
                game.player = (game.player == PLAYER_X) ? PLAYER_O : PLAYER_X;
                
                // Recursively call minimax
                int score = minimax(game, depth - 1, alpha, beta);
                
                // Undo the move
                game.board[i][j] = EMPTY;
                
                // Switch players back
                game.player = (game.player == PLAYER_X) ? PLAYER_O : PLAYER_X;
                
                // Update the best score
                if (game.player == PLAYER_X) {
                    best_score = fmax(best_score, score);
                    alpha = fmax(alpha, score);
                    if (beta <= alpha) {
                        break;
                    }
                } else {
                    best_score = fmin(best_score, score);
                    beta = fmin(beta, score);
                    if (beta <= alpha) {
                        break;
                    }
                }
            }
        }
    }
    
    return best_score;
}

GameState make_move(GameState game, int i, int j) {
    // Check if the move is valid
    if (game.board[i][j] != EMPTY) {
        printf("Invalid move!\n");
        return game;
    }
    
    // Make the move
    game.board[i][j] = game.player;
    
    // Switch players
    game.player = (game.player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    
    // Increase the depth
    game.depth++;
    
    return game;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Create a new game
    GameState game = new_game();
    
    // Print the board
    print_board(game);
    
    // Game loop
    while (check_winner(game) == EMPTY) {
        // Get the player's move
        int i, j;
        printf("Enter your move (row, column): ");
        scanf("%d %d", &i, &j);
        
        // Make the move
        game = make_move(game, i, j);
        
        // Print the board
        print_board(game);
        
        // Check if the player has won
        int winner = check_winner(game);
        if (winner != EMPTY) {
            if (winner == PLAYER_X) {
                printf("You win!\n");
            } else if (winner == PLAYER_O) {
                printf("You lose!\n");
            } else {
                printf("Tie!\n");
            }
            break;
        }
        
        // Get the AI's move
        int best_score = -10000;
        int best_i = -1;
        int best_j = -1;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (game.board[i][j] == EMPTY) {
                    // Make the move
                    GameState new_game = make_move(game, i, j);
                    
                    // Evaluate the move
                    int score = minimax(new_game, game.depth + 1, -10000, 10000);
                    
                    // Undo the move
                    game.board[i][j] = EMPTY;
                    
                    // Update the best move
                    if (score > best_score) {
                        best_score = score;
                        best_i = i;
                        best_j = j;
                    }
                }
            }
        }
        
        // Make the move
        game = make_move(game, best_i, best_j);
        
        // Print the board
        print_board(game);
        
        // Check if the AI has won
        winner = check_winner(game);
        if (winner != EMPTY) {
            if (winner == PLAYER_X) {
                printf("You win!\n");
            } else if (winner == PLAYER_O) {
                printf("You lose!\n");
            } else {
                printf("Tie!\n");
            }
            break;
        }
    }
    
    return 0;
}