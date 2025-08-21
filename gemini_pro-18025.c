//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 3
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player symbols
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game states
#define STATE_PLAYING 0
#define STATE_PLAYER_1_WIN 1
#define STATE_PLAYER_2_WIN 2
#define STATE_DRAW 3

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
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

// Function to print the game board
void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to get the player's move
int get_move(char player) {
    int move;
    while (true) {
        printf("Player %c, enter your move (1-9): ", player);
        scanf("%d", &move);
        move--; // Adjust the move to be zero-based
        if (move >= 0 && move < BOARD_SIZE * BOARD_SIZE && board[move / BOARD_SIZE][move % BOARD_SIZE] == ' ') {
            return move;
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

// Function to make a move on the game board
void make_move(int move, char player) {
    board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
}

// Function to check if the game is over
int check_game_over() {
    // Check for a win
    for (int i = 0; i < 8; i++) {
        if (board[winning_combinations[i][0] / BOARD_SIZE][winning_combinations[i][0] % BOARD_SIZE] != ' ' &&
            board[winning_combinations[i][0] / BOARD_SIZE][winning_combinations[i][0] % BOARD_SIZE] == board[winning_combinations[i][1] / BOARD_SIZE][winning_combinations[i][1] % BOARD_SIZE] &&
            board[winning_combinations[i][0] / BOARD_SIZE][winning_combinations[i][0] % BOARD_SIZE] == board[winning_combinations[i][2] / BOARD_SIZE][winning_combinations[i][2] % BOARD_SIZE]) {
            return board[winning_combinations[i][0] / BOARD_SIZE][winning_combinations[i][0] % BOARD_SIZE] == PLAYER_1 ? STATE_PLAYER_1_WIN : STATE_PLAYER_2_WIN;
        }
    }

    // Check for a draw
    bool draw = true;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                draw = false;
                break;
            }
        }
    }
    return draw ? STATE_DRAW : STATE_PLAYING;
}

// Function to play the game
void play_game() {
    // Initialize the game board
    init_board();

    // Set the current player to player 1
    char current_player = PLAYER_1;

    // Play the game until it is over
    while (check_game_over() == STATE_PLAYING) {
        // Print the game board
        print_board();

        // Get the player's move
        int move = get_move(current_player);

        // Make the move
        make_move(move, current_player);

        // Switch the current player
        current_player = current_player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
    }

    // Print the final game board
    print_board();

    // Announce the winner
    int game_state = check_game_over();
    if (game_state == STATE_PLAYER_1_WIN) {
        printf("Player 1 wins!\n");
    } else if (game_state == STATE_PLAYER_2_WIN) {
        printf("Player 2 wins!\n");
    } else {
        printf("Draw!\n");
    }
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}