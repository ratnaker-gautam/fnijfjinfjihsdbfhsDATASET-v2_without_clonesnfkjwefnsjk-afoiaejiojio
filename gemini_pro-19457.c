//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// The board is represented as a 2D array of characters.
char board[BOARD_SIZE][BOARD_SIZE];

// The player's symbol is 'X'.
const char PLAYER_SYMBOL = 'X';

// The computer's symbol is 'O'.
const char COMPUTER_SYMBOL = 'O';

// The empty symbol is ' '.
const char EMPTY_SYMBOL = ' ';

// The winning combinations are stored in an array of arrays.
const int winning_combinations[8][3] = {
    {0, 1, 2},
    {3, 4, 5},
    {6, 7, 8},
    {0, 3, 6},
    {1, 4, 7},
    {2, 5, 8},
    {0, 4, 8},
    {2, 4, 6}
};

// Prints the board to the console.
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Checks if the board is full.
int is_board_full() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY_SYMBOL) {
                return 0;
            }
        }
    }
    return 1;
}

// Checks if the player has won.
int has_player_won() {
    for (int i = 0; i < 8; i++) {
        if (board[winning_combinations[i][0]] == PLAYER_SYMBOL &&
            board[winning_combinations[i][1]] == PLAYER_SYMBOL &&
            board[winning_combinations[i][2]] == PLAYER_SYMBOL) {
            return 1;
        }
    }
    return 0;
}

// Checks if the computer has won.
int has_computer_won() {
    for (int i = 0; i < 8; i++) {
        if (board[winning_combinations[i][0]] == COMPUTER_SYMBOL &&
            board[winning_combinations[i][1]] == COMPUTER_SYMBOL &&
            board[winning_combinations[i][2]] == COMPUTER_SYMBOL) {
            return 1;
        }
    }
    return 0;
}

// Checks if the game is a draw.
int is_game_draw() {
    return is_board_full() && !has_player_won() && !has_computer_won();
}

// Gets the player's move.
int get_player_move() {
    int move;
    printf("Enter your move (1-9): ");
    scanf("%d", &move);
    return move - 1;
}

// Gets the computer's move.
int get_computer_move() {
    // The computer's move is randomly generated.
    int move = rand() % 9;

    // The computer checks if the move is valid.
    while (board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY_SYMBOL) {
        move = rand() % 9;
    }

    return move;
}

// Makes a move on the board.
void make_move(int move, char symbol) {
    board[move / BOARD_SIZE][move % BOARD_SIZE] = symbol;
}

// Plays a game of Tic-Tac-Toe.
void play_game() {
    // The player starts first.
    int current_player = 0;

    // The game loop runs until the game is over.
    while (!is_board_full() && !has_player_won() && !has_computer_won()) {
        // The player makes a move.
        if (current_player == 0) {
            int move = get_player_move();
            make_move(move, PLAYER_SYMBOL);
        } // The computer makes a move.
        else {
            int move = get_computer_move();
            make_move(move, COMPUTER_SYMBOL);
        }

        // The current player is switched.
        current_player = 1 - current_player;
    }

    // The game is over.
    // The result of the game is printed to the console.
    if (has_player_won()) {
        printf("You win!\n");
    } else if (has_computer_won()) {
        printf("The computer wins!\n");
    } else {
        printf("It's a draw!\n");
    }
}

// The main function.
int main() {
    // The board is initialized to be empty.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY_SYMBOL;
        }
    }

    // The game is played.
    play_game();

    return 0;
}