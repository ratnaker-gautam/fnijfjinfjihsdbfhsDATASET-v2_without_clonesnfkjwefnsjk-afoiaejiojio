//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game board dimensions
#define WIDTH 8
#define HEIGHT 8

// Player and computer pieces
#define PLAYER 'X'
#define COMPUTER 'O'

// Game state
#define PLAYING 0
#define PLAYER_WIN 1
#define COMPUTER_WIN 2
#define DRAW 3

// Function prototypes
void print_board(char board[WIDTH][HEIGHT]);
int check_win(char board[WIDTH][HEIGHT]);
void computer_move(char board[WIDTH][HEIGHT]);
void player_move(char board[WIDTH][HEIGHT]);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = ' ';
        }
    }

    // Game loop
    int state = PLAYING;
    while (state == PLAYING) {
        // Print the game board
        print_board(board);

        // Get the player's move
        player_move(board);

        // Check if the player has won
        state = check_win(board);
        if (state == PLAYER_WIN) {
            break;
        }

        // Get the computer's move
        computer_move(board);

        // Check if the computer has won
        state = check_win(board);
        if (state == COMPUTER_WIN) {
            break;
        }

        // Check for a draw
        if (state == PLAYING) {
            int draw = 1;
            for (int i = 0; i < WIDTH; i++) {
                for (int j = 0; j < HEIGHT; j++) {
                    if (board[i][j] == ' ') {
                        draw = 0;
                        break;
                    }
                }
            }
            if (draw) {
                state = DRAW;
            }
        }
    }

    // Print the final game state
    print_board(board);
    switch (state) {
        case PLAYER_WIN:
            printf("You win!\n");
            break;
        case COMPUTER_WIN:
            printf("The computer wins!\n");
            break;
        case DRAW:
            printf("It's a draw!\n");
            break;
    }

    return 0;
}

void print_board(char board[WIDTH][HEIGHT]) {
    printf("   1 2 3 4 5 6 7 8\n");
    printf("  -------------------\n");
    for (int i = 0; i < WIDTH; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < HEIGHT; j++) {
            printf("|%c", board[i][j]);
        }
        printf("|\n");
    }
    printf("  -------------------\n");
}

int check_win(char board[WIDTH][HEIGHT]) {
    // Check for horizontal wins
    for (int i = 0; i < WIDTH; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][3] && board[i][3] == board[i][4] && board[i][4] == board[i][5] && board[i][5] == board[i][6] && board[i][6] == board[i][7]) {
            return board[i][0] == PLAYER ? PLAYER_WIN : COMPUTER_WIN;
        }
    }

    // Check for vertical wins
    for (int i = 0; i < HEIGHT; i++) {
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[2][i] == board[3][i] && board[3][i] == board[4][i] && board[4][i] == board[5][i] && board[5][i] == board[6][i] && board[6][i] == board[7][i]) {
            return board[0][i] == PLAYER ? PLAYER_WIN : COMPUTER_WIN;
        }
    }

    // Check for diagonal wins
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == board[3][3] && board[3][3] == board[4][4] && board[4][4] == board[5][5] && board[5][5] == board[6][6] && board[6][6] == board[7][7]) {
        return board[0][0] == PLAYER ? PLAYER_WIN : COMPUTER_WIN;
    }
    if (board[0][7] != ' ' && board[0][7] == board[1][6] && board[1][6] == board[2][5] && board[2][5] == board[3][4] && board[3][4] == board[4][3] && board[4][3] == board[5][2] && board[5][2] == board[6][1] && board[6][1] == board[7][0]) {
        return board[0][7] == PLAYER ? PLAYER_WIN : COMPUTER_WIN;
    }

    // No winner yet
    return PLAYING;
}

void computer_move(char board[WIDTH][HEIGHT]) {
    // Get a list of all possible moves
    int possible_moves[WIDTH * HEIGHT];
    int num_possible_moves = 0;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (board[i][j] == ' ') {
                possible_moves[num_possible_moves] = i * HEIGHT + j;
                num_possible_moves++;
            }
        }
    }

    // Choose a random move
    int move = possible_moves[rand() % num_possible_moves];

    // Make the move
    board[move / HEIGHT][move % HEIGHT] = COMPUTER;
}

void player_move(char board[WIDTH][HEIGHT]) {
    int move;
    do {
        printf("Enter your move (1-64): ");
        scanf("%d", &move);
    } while (move < 1 || move > 64 || board[(move - 1) / HEIGHT][(move - 1) % HEIGHT] != ' ');

    // Make the move
    board[(move - 1) / HEIGHT][(move - 1) % HEIGHT] = PLAYER;
}