//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent the game board
typedef struct {
    char board[WIDTH][HEIGHT];
    int score;
} game_board_t;

// Function to print the game board
void print_board(game_board_t *board) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%c", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to get a character from the user
char get_char(void) {
    char c;
    printf("Enter a character: ");
    scanf(" %c", &c);
    return c;
}

// Function to handle user input
void handle_input(game_board_t *board) {
    char c;
    int i, j;

    // Get the current character from the user
    c = get_char();

    // Check if the character is a letter
    if (isalpha(c)) {
        // Find the position of the character on the board
        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (board->board[i][j] == ' ') {
                    board->board[i][j] = c;
                    break;
                }
            }
        }
    } else {
        // If the character is not a letter, print an error message
        printf("Invalid character. Please enter a letter.\n");
    }
}

// Function to check if the game is over
int is_game_over(game_board_t *board) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board->board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

// Main game loop
int main() {
    game_board_t board;
    int turn = 0;

    // Initialize the game board
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board.board[i][j] = ' ';
        }
    }

    board.score = 0;

    // Game loop
    while (!is_game_over(&board)) {
        // Print the game board
        print_board(&board);

        // Get the user's input
        handle_input(&board);

        // Update the game board
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (board.board[i][j] == ' ') {
                    board.board[i][j] = 'X';
                    board.score++;
                }
            }
        }

        // Check if the game is over
        if (is_game_over(&board)) {
            break;
        }

        // Switch turns
        turn++;
        if (turn % 2 == 0) {
            printf("Your turn is over. It's my turn now.\n");
        } else {
            printf("My turn is over. It's your turn now.\n");
        }
    }

    // Print the final score
    printf("The final score is: %d\n", board.score);

    return 0;
}