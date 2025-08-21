//GEMINI-pro DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_WIDTH 8
#define BOARD_HEIGHT 8

// Define the player types
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER_ONE_WINS 1
#define GAME_STATE_PLAYER_TWO_WINS 2
#define GAME_STATE_TIE 3

// Define the game board
char board[BOARD_WIDTH][BOARD_HEIGHT];

// Define the current player
char current_player = PLAYER_ONE;

// Define the game state
int game_state = GAME_STATE_PLAYING;

// Declare the functions
void initialize_board();
void print_board();
int check_for_win();
void switch_player();
int play_game();

// Main function
int main() {
    // Initialize the game board
    initialize_board();

    // Print the game board
    print_board();

    // Play the game
    play_game();

    // Print the game result
    switch (game_state) {
        case GAME_STATE_PLAYER_ONE_WINS:
            printf("Player One wins!\n");
            break;
        case GAME_STATE_PLAYER_TWO_WINS:
            printf("Player Two wins!\n");
            break;
        case GAME_STATE_TIE:
            printf("Tie game!\n");
            break;
    }

    return 0;
}

// Initialize the game board
void initialize_board() {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j] = ' ';
        }
    }
}

// Print the game board
void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_WIDTH; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_WIDTH; j++) {
            printf("%c ", board[j][i]);
        }
        printf("\n");
    }
}

// Check for a win
int check_for_win() {
    // Check for a horizontal win
    for (int i = 0; i < BOARD_WIDTH; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WINS : GAME_STATE_PLAYER_TWO_WINS;
        }
    }

    // Check for a vertical win
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WINS : GAME_STATE_PLAYER_TWO_WINS;
        }
    }

    // Check for a diagonal win
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WINS : GAME_STATE_PLAYER_TWO_WINS;
    }
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WINS : GAME_STATE_PLAYER_TWO_WINS;
    }

    // Check for a tie
    int num_empty_cells = 0;
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (board[i][j] == ' ') {
                num_empty_cells++;
            }
        }
    }
    if (num_empty_cells == 0) {
        return GAME_STATE_TIE;
    }

    // No win yet
    return GAME_STATE_PLAYING;
}

// Switch the current player
void switch_player() {
    current_player = current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE;
}

// Play the game
int play_game() {
    while (game_state == GAME_STATE_PLAYING) {
        // Get the player's move
        int row, column;
        do {
            printf("Player %c, enter your move (row, column): ", current_player);
            scanf("%d %d", &row, &column);
        } while (row < 1 || row > BOARD_WIDTH || column < 1 || column > BOARD_HEIGHT || board[row - 1][column - 1] != ' ');

        // Place the player's move on the board
        board[row - 1][column - 1] = current_player;

        // Check for a win
        game_state = check_for_win();

        // Switch the current player
        switch_player();

        // Print the game board
        print_board();
    }

    return game_state;
}