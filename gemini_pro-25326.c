//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the game board
char board[3][3] = {
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};

// Function to print the game board
void print_board() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("| %c ", board[i][j]);
        }
        printf("|\n");
    }
    printf("\n");
}

// Function to check if the game is over
int check_game_over() {
    // Check if there is a winner
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    // Check if there is a tie
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 2;
}

// Function to get the player's move
void get_player_move() {
    int row, col;
    printf("Enter your move (row, col): ");
    scanf("%d %d", &row, &col);
    while (row < 1 || row > 3 || col < 1 || col > 3 || board[row - 1][col - 1] != ' ') {
        printf("Invalid move. Enter your move (row, col): ");
        scanf("%d %d", &row, &col);
    }
    board[row - 1][col - 1] = 'X';
}

// Function to get the computer's move
void get_computer_move() {
    // Check if the computer can win
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                if (check_game_over() == 1) {
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }

    // Check if the player can win
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'X';
                if (check_game_over() == 1) {
                    board[i][j] = 'O';
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }

    // Choose a random move
    srand(time(NULL));
    int row, col;
    do {
        row = rand() % 3;
        col = rand() % 3;
    } while (board[row][col] != ' ');
    board[row][col] = 'O';
}

// Main game loop
int main() {
    int game_over = 0;
    while (!game_over) {
        print_board();
        get_player_move();
        game_over = check_game_over();
        if (!game_over) {
            get_computer_move();
            game_over = check_game_over();
        }
    }

    if (game_over == 1) {
        printf("You win!\n");
    } else if (game_over == 2) {
        printf("Tie!\n");
    } else {
        printf("You lose!\n");
    }

    return 0;
}