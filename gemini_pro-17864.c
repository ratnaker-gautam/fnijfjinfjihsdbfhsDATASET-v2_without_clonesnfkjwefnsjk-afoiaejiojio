//GEMINI-pro DATASET v1.0 Category: Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the player symbols
#define X 'X'
#define O 'O'

// Define the game state
#define IN_PROGRESS 0
#define DRAW 1
#define X_WINS 2
#define O_WINS 3

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Define the current player
char current_player = X;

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
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to get the player's move
int get_move() {
    int move;
    printf("Enter your move (0-%d): ", BOARD_SIZE - 1);
    scanf("%d", &move);
    return move;
}

// Function to make a move
void make_move(int move) {
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;

    if (board[row][col] == ' ') {
        board[row][col] = current_player;
        current_player = (current_player == X) ? O : X;
    }
}

// Function to check if the game is over
int check_game_over() {
    // Check for rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2]) {
            return (board[i][0] == X) ? X_WINS : O_WINS;
        }
    }

    // Check for columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != ' ' &&
            board[0][j] == board[1][j] &&
            board[1][j] == board[2][j]) {
            return (board[0][j] == X) ? X_WINS : O_WINS;
        }
    }

    // Check for diagonals
    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) {
        return (board[0][0] == X) ? X_WINS : O_WINS;
    }

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) {
        return (board[0][2] == X) ? X_WINS : O_WINS;
    }

    // Check for draw
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != ' ') {
                count++;
            }
        }
    }

    if (count == BOARD_SIZE * BOARD_SIZE) {
        return DRAW;
    }

    return IN_PROGRESS;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game board
    init_board();

    // Print the initial game board
    print_board();

    // Game loop
    while (1) {
        // Get the player's move
        int move = get_move();

        // Make the move
        make_move(move);

        // Print the updated game board
        print_board();

        // Check if the game is over
        int game_over = check_game_over();

        // Print the game result
        if (game_over == X_WINS) {
            printf("X wins!\n");
            break;
        } else if (game_over == O_WINS) {
            printf("O wins!\n");
            break;
        } else if (game_over == DRAW) {
            printf("Draw!\n");
            break;
        }
    }

    return 0;
}