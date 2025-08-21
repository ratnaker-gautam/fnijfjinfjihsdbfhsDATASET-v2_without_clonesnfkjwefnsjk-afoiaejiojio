//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5

// Function to generate a random number between min and max
int random_number(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to print the game board
void print_board(char board[NUM_ROWS][NUM_COLS]) {
    int i, j;

    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the game is over
int check_game_over(char board[NUM_ROWS][NUM_COLS]) {
    int i, j;

    // Check if there are any empty cells
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }

    // Check if there are any winning combinations
    for (i = 0; i < NUM_ROWS; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] != ' ') {
            return 1;
        }
        if (board[i][3] == board[i][4] && board[i][4] == board[i][5] && board[i][4] != ' ') {
            return 1;
        }
    }

    for (j = 0; j < NUM_COLS; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[1][j] != ' ') {
            return 1;
        }
        if (board[3][j] == board[4][j] && board[4][j] == board[5][j] && board[4][j] != ' ') {
            return 1;
        }
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[1][1] != ' ') {
        return 1;
    }
    if (board[0][5] == board[1][4] && board[1][4] == board[2][3] && board[1][4] != ' ') {
        return 1;
    }
    if (board[5][5] == board[4][4] && board[4][4] == board[3][3] && board[4][4] != ' ') {
        return 1;
    }
    if (board[5][0] == board[4][1] && board[4][1] == board[3][2] && board[4][1] != ' ') {
        return 1;
    }

    // No empty cells and no winning combinations, so the game is over
    return 2;
}

// Function to get the next move from the player
void get_player_move(char board[NUM_ROWS][NUM_COLS]) {
    int row, col;

    // Get the row and column of the move
    printf("Enter the row and column of your move (e.g. 1 3): ");
    scanf("%d %d", &row, &col);

    // Check if the move is valid
    while (row < 1 || row > NUM_ROWS || col < 1 || col > NUM_COLS || board[row - 1][col - 1] != ' ') {
        printf("Invalid move. Please enter a valid move: ");
        scanf("%d %d", &row, &col);
    }

    // Place the player's move on the board
    board[row - 1][col - 1] = 'X';
}

// Function to get the next move from the computer
void get_computer_move(char board[NUM_ROWS][NUM_COLS]) {
    int row, col;

    // Generate a random row and column for the computer's move
    row = random_number(0, NUM_ROWS - 1);
    col = random_number(0, NUM_COLS - 1);

    // Check if the move is valid
    while (board[row][col] != ' ') {
        // Generate a new random row and column
        row = random_number(0, NUM_ROWS - 1);
        col = random_number(0, NUM_COLS - 1);
    }

    // Place the computer's move on the board
    board[row][col] = 'O';
}

// Main function
int main() {
    char board[NUM_ROWS][NUM_COLS];
    int game_over;

    // Initialize the game board
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            board[i][j] = ' ';
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Play the game until it is over
    do {
        // Print the game board
        print_board(board);

        // Get the next move from the player
        get_player_move(board);

        // Check if the game is over
        game_over = check_game_over(board);

        // If the game is not over, get the next move from the computer
        if (!game_over) {
            get_computer_move(board);

            // Check if the game is over
            game_over = check_game_over(board);
        }
    } while (!game_over);

    // Print the game board
    print_board(board);

    // Announce the winner
    if (game_over == 1) {
        printf("Player wins!\n");
    } else if (game_over == 2) {
        printf("Computer wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}