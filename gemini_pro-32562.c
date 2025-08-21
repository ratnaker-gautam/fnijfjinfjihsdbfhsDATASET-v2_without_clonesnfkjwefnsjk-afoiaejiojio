//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 9
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player types
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define the game states
#define GAME_RUNNING 0
#define GAME_X_WIN 1
#define GAME_O_WIN 2
#define GAME_DRAW 3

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
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to get the player's move
int get_move(char player) {
    int move;
    printf("Player %c, please enter your move (1-9): ", player);
    scanf("%d", &move);
    return move - 1;
}

// Function to check if the move is valid
int is_valid_move(int move) {
    return (move >= 0 && move < BOARD_SIZE && board[move / BOARD_SIZE][move % BOARD_SIZE] == ' ');
}

// Function to make the move
void make_move(int move, char player) {
    board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
}

// Function to check if the game is over
int is_game_over() {
    // Check for a win in rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return (board[i][0] == PLAYER_X) ? GAME_X_WIN : GAME_O_WIN;
        }
    }

    // Check for a win in columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return (board[0][j] == PLAYER_X) ? GAME_X_WIN : GAME_O_WIN;
        }
    }

    // Check for a win in diagonals
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return (board[0][0] == PLAYER_X) ? GAME_X_WIN : GAME_O_WIN;
    }
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return (board[0][2] == PLAYER_X) ? GAME_X_WIN : GAME_O_WIN;
    }

    // Check for a draw
    int num_empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                num_empty_cells++;
            }
        }
    }
    if (num_empty_cells == 0) {
        return GAME_DRAW;
    }

    // The game is still running
    return GAME_RUNNING;
}


int main()
{
    // Seed the random number generator
    srand(time(NULL));
    init_board();
    char player = PLAYER_X;
    int game_state = GAME_RUNNING;
    while (game_state == GAME_RUNNING) {
        print_board();
        int move = get_move(player);
        while (!is_valid_move(move)) {
            printf("Invalid move. Please try again.\n");
            move = get_move(player);
        }
        make_move(move, player);
        game_state = is_game_over();
        player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    print_board();

    if (game_state == GAME_X_WIN) {
        printf("Player X wins!\n");
    } else if (game_state == GAME_O_WIN) {
        printf("Player O wins!\n");
    } else if (game_state == GAME_DRAW) {
        printf("The game is a draw.\n");
    }
    return 0;
}