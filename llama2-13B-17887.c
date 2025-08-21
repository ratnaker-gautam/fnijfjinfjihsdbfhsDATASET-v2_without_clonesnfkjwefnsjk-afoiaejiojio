//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 20
#define MIN_VALUE 1
#define MAX_VALUE 6

// Define the game board
char board[MAX_LENGTH][MAX_LENGTH];
int score[MAX_LENGTH][MAX_LENGTH];

// Define the game variables
int turn = 0;
int row = 0;
int col = 0;
int move = 0;

// Define the game functions
void init_board();
void print_board();
void make_move(int row, int col);
void check_win();
void reset_board();

// Game loop
int main() {
    init_board();
    while (1) {
        print_board();
        scanf("%d %d", &row, &col);
        make_move(row, col);
        check_win();
        if (turn == 2) {
            break;
        }
    }
    reset_board();
    return 0;
}

// Initialize the game board
void init_board() {
    for (int i = 0; i < MAX_LENGTH; i++) {
        for (int j = 0; j < MAX_LENGTH; j++) {
            board[i][j] = MIN_VALUE;
            score[i][j] = 0;
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < MAX_LENGTH; i++) {
        for (int j = 0; j < MAX_LENGTH; j++) {
            printf("%c", board[i][j] + 'A');
        }
        printf("\n");
    }
}

// Make a move
void make_move(int row, int col) {
    if (row < 0 || row >= MAX_LENGTH || col < 0 || col >= MAX_LENGTH) {
        printf("Invalid move. Please try again.\n");
        return;
    }
    if (board[row][col] != MIN_VALUE) {
        printf("That space is already occupied. Please try again.\n");
        return;
    }
    board[row][col] = turn;
    score[row][col] = turn * turn;
    turn++;
}

// Check for a win
void check_win() {
    for (int i = 0; i < MAX_LENGTH; i++) {
        for (int j = 0; j < MAX_LENGTH; j++) {
            if (board[i][j] == MIN_VALUE) {
                continue;
            }
            if (board[i][j] == board[i][j + 1] && board[i][j + 1] == board[i + 1][j + 1]) {
                printf("Congratulations, you won! Your score is %d\n", score[i][j]);
                return;
            }
        }
    }
}

// Reset the game board
void reset_board() {
    for (int i = 0; i < MAX_LENGTH; i++) {
        for (int j = 0; j < MAX_LENGTH; j++) {
            board[i][j] = MIN_VALUE;
            score[i][j] = 0;
        }
    }
    turn = 0;
}