//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// The board is represented as a 2D array of characters.
char board[BOARD_SIZE][BOARD_SIZE];

// The player who is currently taking their turn.
char current_player;

// The winner of the game.
char winner;

// Initializes the game board.
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

// Prints the game board to the console.
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Checks if the game is over.
int is_game_over() {
    // Check for a winner.
    if (winner != ' ') {
        return 1;
    }

    // Check for a tie.
    int num_empty_spaces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                num_empty_spaces++;
            }
        }
    }

    if (num_empty_spaces == 0) {
        return 1;
    }

    // The game is not over.
    return 0;
}

// Gets the next move from the player.
void get_player_move() {
    int row, col;

    printf("Enter your move (row, col): ");
    scanf("%d %d", &row, &col);

    // Check if the move is valid.
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != ' ') {
        printf("Invalid move. Try again.\n");
        get_player_move();
    } else {
        // The move is valid.
        board[row][col] = current_player;
    }
}

// Gets the next move from the AI.
void get_ai_move() {
    // TODO: Implement the AI algorithm.
}

// Checks if the game has been won.
int is_winner() {
    // Check for a winner in each row.
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
            winner = board[i][0];
            return 1;
        }
    }

    // Check for a winner in each column.
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
            winner = board[0][i];
            return 1;
        }
    }

    // Check for a winner in each diagonal.
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        winner = board[0][0];
        return 1;
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        winner = board[0][2];
        return 1;
    }

    // The game has not been won yet.
    return 0;
}

// Plays the game.
void play_game() {
    // Initialize the game board.
    init_board();

    // Set the current player to 'X'.
    current_player = 'X';

    // Play the game until it is over.
    while (!is_game_over()) {
        // Get the next move from the player.
        get_player_move();

        // Check if the player has won.
        if (is_winner()) {
            break;
        }

        // Get the next move from the AI.
        get_ai_move();

        // Check if the AI has won.
        if (is_winner()) {
            break;
        }

        // Switch the current player.
        current_player = (current_player == 'X') ? 'O' : 'X';
    }

    // Print the winner of the game.
    if (winner != ' ') {
        printf("The winner is %c!\n", winner);
    } else {
        printf("The game ended in a tie.\n");
    }
}

int main() {
    // Play the game.
    play_game();

    return 0;
}