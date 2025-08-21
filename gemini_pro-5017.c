//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a player
struct player {
    char name[50];
    int score;
};

// Function to initialize a player
void init_player(struct player *player, char *name) {
    strcpy(player->name, name);
    player->score = 0;
}

// Function to print the game board
void print_board(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a player has won
int check_win(char board[3][3], char player) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

// Function to get the player's move
int get_move(char board[3][3], char player) {
    int row, col;

    do {
        printf("Player %c, enter your move (row, column): ", player);
        scanf("%d %d", &row, &col);
    } while (row < 1 || row > 3 || col < 1 || col > 3 || board[row - 1][col - 1] != ' ');

    board[row - 1][col - 1] = player;
}

// Function to play the game
void play_game() {
    // Initialize the game board
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };

    // Initialize the players
    struct player player1, player2;
    init_player(&player1, "Player 1");
    init_player(&player2, "Player 2");

    // Determine who goes first
    int turn = 1;

    // Play the game until someone wins or there is a draw
    while (1) {
        // Print the game board
        print_board(board);

        // Get the player's move
        if (turn == 1) {
            get_move(board, 'X');
        } else {
            get_move(board, 'O');
        }

        // Check if the player has won
        int win = check_win(board, (turn == 1) ? 'X' : 'O');
        if (win) {
            if (turn == 1) {
                printf("Player 1 wins!\n");
            } else {
                printf("Player 2 wins!\n");
            }
            break;
        }

        // Check if there is a draw
        int draw = 1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    draw = 0;
                }
            }
        }
        if (draw) {
            printf("Draw!\n");
            break;
        }

        // Switch turns
        turn = (turn == 1) ? 2 : 1;
    }
}

// Main function
int main() {
    // Play the game
    play_game();

    return 0;
}