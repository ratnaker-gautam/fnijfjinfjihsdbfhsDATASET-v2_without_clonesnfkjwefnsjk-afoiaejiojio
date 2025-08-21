//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the game board
char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

// Define the player symbols
char player1_symbol = 'X';
char player2_symbol = 'O';

// Define the game state
enum game_state {
    PLAYING,
    PLAYER1_WIN,
    PLAYER2_WIN,
    DRAW
};

// Function to print the game board
void print_board() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a player has won
enum game_state check_win() {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == player1_symbol) {
                return PLAYER1_WIN;
            } else if (board[i][0] == player2_symbol) {
                return PLAYER2_WIN;
            }
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            if (board[0][j] == player1_symbol) {
                return PLAYER1_WIN;
            } else if (board[0][j] == player2_symbol) {
                return PLAYER2_WIN;
            }
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == player1_symbol) {
            return PLAYER1_WIN;
        } else if (board[0][0] == player2_symbol) {
            return PLAYER2_WIN;
        }
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == player1_symbol) {
            return PLAYER1_WIN;
        } else if (board[0][2] == player2_symbol) {
            return PLAYER2_WIN;
        }
    }

    // Check for a draw
    int count = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != '1' && board[i][j] != '2' && board[i][j] != '3' && board[i][j] != '4' && board[i][j] != '5' && board[i][j] != '6' && board[i][j] != '7' && board[i][j] != '8' && board[i][j] != '9') {
                count++;
            }
        }
    }
    if (count == 9) {
        return DRAW;
    }

    // Otherwise, the game is still playing
    return PLAYING;
}

// Function to get the player's move
int get_move(char symbol) {
    int move;
    while (1) {
        printf("Player %c, enter your move (1-9): ", symbol);
        scanf("%d", &move);
        if (move < 1 || move > 9) {
            printf("Invalid move. Please enter a number between 1 and 9.\n");
        } else if (board[(move - 1) / 3][(move - 1) % 3] != '1' && board[(move - 1) / 3][(move - 1) % 3] != '2' && board[(move - 1) / 3][(move - 1) % 3] != '3' && board[(move - 1) / 3][(move - 1) % 3] != '4' && board[(move - 1) / 3][(move - 1) % 3] != '5' && board[(move - 1) / 3][(move - 1) % 3] != '6' && board[(move - 1) / 3][(move - 1) % 3] != '7' && board[(move - 1) / 3][(move - 1) % 3] != '8' && board[(move - 1) / 3][(move - 1) % 3] != '9') {
            printf("That square is already taken. Please choose another one.\n");
        } else {
            break;
        }
    }
    return move;
}

// Function to play the game
void play_game() {
    // Initialize the game state
    enum game_state state = PLAYING;

    // Get the player's names
    char player1_name[20];
    char player2_name[20];
    printf("Enter the name of player 1: ");
    scanf("%s", player1_name);
    printf("Enter the name of player 2: ");
    scanf("%s", player2_name);

    // Loop until the game is over
    while (state == PLAYING) {
        // Print the game board
        print_board();

        // Get the player 1's move
        int move = get_move(player1_symbol);

        // Update the game board
        board[(move - 1) / 3][(move - 1) % 3] = player1_symbol;

        // Check if player 1 has won
        state = check_win();

        // If player 1 has not won, get the player 2's move
        if (state == PLAYING) {
            // Print the game board
            print_board();

            // Get the player 2's move
            move = get_move(player2_symbol);

            // Update the game board
            board[(move - 1) / 3][(move - 1) % 3] = player2_symbol;

            // Check if player 2 has won
            state = check_win();
        }
    }

    // Print the game board
    print_board();

    // Announce the winner or draw
    if (state == PLAYER1_WIN) {
        printf("%s wins!\n", player1_name);
    } else if (state == PLAYER2_WIN) {
        printf("%s wins!\n", player2_name);
    } else {
        printf("Draw!\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}