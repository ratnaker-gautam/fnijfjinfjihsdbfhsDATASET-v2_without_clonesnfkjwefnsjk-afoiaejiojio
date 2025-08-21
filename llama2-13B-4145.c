//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent the game board
typedef struct {
    char board[WIDTH][HEIGHT];
    int score;
} game_board;

// Function to print the game board
void print_board(game_board *board) {
    int i, j;

    printf("==============================\n");
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%c", board->board[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", board->score);
}

// Function to get a character from the user
char get_char() {
    char ch;
    printf("Enter a character: ");
    scanf(" %c", &ch);
    return ch;
}

// Function to move the snake
void move_snake(game_board *board, int dir) {
    int i, j;

    // Check if the snake has reached the edge of the board
    if (board->board[dir][0] == 'X') {
        board->board[dir][0] = ' ';
        board->score++;
    }

    // Move the snake
    for (i = 0; i < dir; i++) {
        board->board[i][j] = board->board[i + dir][j];
    }

    // Update the snake's position
    board->board[dir][j] = 'X';
}

// Main game loop
void game_loop(game_board *board) {
    int dir, ch;

    // Print the game board
    print_board(board);

    // Get a character from the user
    ch = get_char();

    // Move the snake
    move_snake(board, ch - 'A');

    // Check if the game is over
    if (board->board[0][0] == 'X') {
        printf("Game over! Your score is %d\n", board->score);
        return;
    }

    // Check if the snake has collided with the wall
    if (board->board[WIDTH - 1][0] == 'X' || board->board[0][HEIGHT - 1] == 'X') {
        printf("Game over! Your score is %d\n", board->score);
        return;
    }

    // Move to the next frame
    board->board[0][0] = ' ';
    board->score = 0;
}

int main() {
    game_board board;

    // Initialize the game board
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board.board[i][j] = ' ';
        }
    }

    // Start the game loop
    game_loop(&board);

    return 0;
}