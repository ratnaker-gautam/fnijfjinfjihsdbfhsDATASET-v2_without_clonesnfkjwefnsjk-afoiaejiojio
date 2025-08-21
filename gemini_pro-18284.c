//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
char board[3][3];

// Define the player symbols
char player1_symbol = 'X';
char player2_symbol = 'O';

// Define the game state
enum game_state {
    IN_PROGRESS,
    PLAYER1_WIN,
    PLAYER2_WIN,
    TIE
};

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

// Function to initialize the game board
void initialize_board() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }
}

// Function to print the game board
void print_board() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c |", board[i][j]);
        }
        printf("\n---+---+---\n");
    }
    printf("\n");
}

// Function to get the player's move
int get_player_move(char player_symbol) {
    int move;
    while (1) {
        printf("Player %c, enter your move (1-9): ", player_symbol);
        scanf("%d", &move);
        move--; // Adjust the move to zero-based indexing
        if (move < 0 || move > 8) {
            printf("Invalid move. Please enter a number between 1 and 9.\n");
        } else if (board[move / 3][move % 3] != ' ') {
            printf("This square is already occupied. Please choose another square.\n");
        } else {
            break;
        }
    }
    return move;
}

// Function to check if the game is over
enum game_state check_game_over() {
    // Check for a win
    for (int i = 0; i < 8; i++) {
        if (board[winning_combinations[i][0] / 3][winning_combinations[i][0] % 3] != ' ' &&
            board[winning_combinations[i][0] / 3][winning_combinations[i][0] % 3] == board[winning_combinations[i][1] / 3][winning_combinations[i][1] % 3] &&
            board[winning_combinations[i][0] / 3][winning_combinations[i][0] % 3] == board[winning_combinations[i][2] / 3][winning_combinations[i][2] % 3]) {
            if (board[winning_combinations[i][0] / 3][winning_combinations[i][0] % 3] == player1_symbol) {
                return PLAYER1_WIN;
            } else {
                return PLAYER2_WIN;
            }
        }
    }

    // Check for a tie
    int num_empty_squares = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                num_empty_squares++;
            }
        }
    }
    if (num_empty_squares == 0) {
        return TIE;
    }

    // The game is still in progress
    return IN_PROGRESS;
}

// Function to play the game
void play_game() {
    // Initialize the game board
    initialize_board();

    // Print the game board
    print_board();

    // Set the current player to player 1
    char current_player = player1_symbol;

    // Loop until the game is over
    while (check_game_over() == IN_PROGRESS) {
        // Get the player's move
        int move = get_player_move(current_player);

        // Update the game board
        board[move / 3][move % 3] = current_player;

        // Print the game board
        print_board();

        // Switch the current player
        if (current_player == player1_symbol) {
            current_player = player2_symbol;
        } else {
            current_player = player1_symbol;
        }
    }

    // Print the game over message
    switch (check_game_over()) {
        case PLAYER1_WIN:
            printf("Player 1 wins!\n");
            break;
        case PLAYER2_WIN:
            printf("Player 2 wins!\n");
            break;
        case TIE:
            printf("Tie game!\n");
            break;
    }
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}