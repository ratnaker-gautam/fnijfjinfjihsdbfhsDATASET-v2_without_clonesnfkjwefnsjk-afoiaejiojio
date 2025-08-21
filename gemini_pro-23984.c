//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 5

// Define the player types
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER_1_WIN 1
#define GAME_STATE_PLAYER_2_WIN 2
#define GAME_STATE_DRAW 3

// Define the winning combinations
int winning_combinations[8][3] = {
    {0, 1, 2},
    {3, 4, 5},
    {6, 7, 8},
    {0, 3, 6},
    {1, 4, 7},
    {2, 5, 8},
    {0, 4, 8},
    {2, 4, 6},
};

// Define the game board
char game_board[BOARD_SIZE * BOARD_SIZE];

// Define the current player
char current_player;

// Define the game state
int game_state;

// Function to initialize the game
void initialize_game() {
    // Set the game board to all empty spaces
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        game_board[i] = ' ';
    }

    // Set the current player to player 1
    current_player = PLAYER_1;

    // Set the game state to playing
    game_state = GAME_STATE_PLAYING;
}

// Function to print the game board
void print_game_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf(" %c | %c | %c \n", game_board[i * BOARD_SIZE + 0], game_board[i * BOARD_SIZE + 1], game_board[i * BOARD_SIZE + 2]);
        if (i < BOARD_SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

// Function to get the player's move
int get_player_move() {
    int move;
    printf("Player %c, enter your move (1-%d): ", current_player, BOARD_SIZE * BOARD_SIZE);
    scanf("%d", &move);
    return move - 1;
}

// Function to make a move
void make_move(int move) {
    // Check if the move is valid
    if (move < 0 || move >= BOARD_SIZE * BOARD_SIZE || game_board[move] != ' ') {
        printf("Invalid move. Please try again.\n");
        return;
    }

    // Make the move
    game_board[move] = current_player;

    // Check if the game is over
    check_game_over();

    // Switch the current player
    if (current_player == PLAYER_1) {
        current_player = PLAYER_2;
    } else {
        current_player = PLAYER_1;
    }
}

// Function to check if the game is over
void check_game_over() {
    // Check if there is a winner
    for (int i = 0; i < 8; i++) {
        if (game_board[winning_combinations[i][0]] == game_board[winning_combinations[i][1]] &&
            game_board[winning_combinations[i][1]] == game_board[winning_combinations[i][2]] &&
            game_board[winning_combinations[i][0]] != ' ') {
            // We have a winner
            game_state = current_player == PLAYER_1 ? GAME_STATE_PLAYER_1_WIN : GAME_STATE_PLAYER_2_WIN;
            return;
        }
    }

    // Check if there is a draw
    int num_empty_spaces = 0;
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        if (game_board[i] == ' ') {
            num_empty_spaces++;
        }
    }
    if (num_empty_spaces == 0) {
        game_state = GAME_STATE_DRAW;
        return;
    }

    // The game is still playing
    game_state = GAME_STATE_PLAYING;
}

// Function to play the game
void play_game() {
    // Initialize the game
    initialize_game();

    // Print the game board
    print_game_board();

    // While the game is still playing
    while (game_state == GAME_STATE_PLAYING) {
        // Get the player's move
        int move = get_player_move();

        // Make the move
        make_move(move);

        // Print the game board
        print_game_board();
    }

    // Print the game result
    if (game_state == GAME_STATE_PLAYER_1_WIN) {
        printf("Player 1 wins!\n");
    } else if (game_state == GAME_STATE_PLAYER_2_WIN) {
        printf("Player 2 wins!\n");
    } else if (game_state == GAME_STATE_DRAW) {
        printf("Draw!\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}