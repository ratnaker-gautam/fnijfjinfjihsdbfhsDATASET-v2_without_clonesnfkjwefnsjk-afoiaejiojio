//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the game board dimensions
#define BOARD_WIDTH 10
#define BOARD_HEIGHT 10

// Define the player's starting position
#define PLAYER_START_X 0
#define PLAYER_START_Y 0

// Define the goal position
#define GOAL_X 9
#define GOAL_Y 9

// Define the types of tiles
typedef enum {
    TILE_EMPTY,
    TILE_WALL,
    TILE_GOAL
} TileType;

// Define the game board
TileType board[BOARD_WIDTH][BOARD_HEIGHT];

// Define the player's position
int player_x = PLAYER_START_X;
int player_y = PLAYER_START_Y;

// Function to initialize the game board
void init_board() {
    // Set all tiles to empty
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j] = TILE_EMPTY;
        }
    }

    // Set the walls
    for (int i = 1; i < BOARD_WIDTH - 1; i++) {
        board[i][0] = TILE_WALL;
        board[i][BOARD_HEIGHT - 1] = TILE_WALL;
    }
    for (int j = 1; j < BOARD_HEIGHT - 1; j++) {
        board[0][j] = TILE_WALL;
        board[BOARD_WIDTH - 1][j] = TILE_WALL;
    }

    // Set the goal
    board[GOAL_X][GOAL_Y] = TILE_GOAL;
}

// Function to print the game board
void print_board() {
    // Clear the screen
    system("clear");

    // Print the board
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            switch (board[i][j]) {
                case TILE_EMPTY:
                    printf(" ");
                    break;
                case TILE_WALL:
                    printf("#");
                    break;
                case TILE_GOAL:
                    printf("G");
                    break;
            }
        }
        printf("\n");
    }

    // Print the player's position
    printf("Player: (%d, %d)\n", player_x, player_y);
}

// Function to get the player's input
char get_input() {
    char input;

    // Get the input from the user
    printf("Enter a move (w, a, s, d): ");
    scanf(" %c", &input);

    return input;
}

// Function to move the player
void move_player(char input) {
    switch (input) {
        case 'w':
            if (board[player_x][player_y - 1] != TILE_WALL) {
                player_y--;
            }
            break;
        case 'a':
            if (board[player_x - 1][player_y] != TILE_WALL) {
                player_x--;
            }
            break;
        case 's':
            if (board[player_x][player_y + 1] != TILE_WALL) {
                player_y++;
            }
            break;
        case 'd':
            if (board[player_x + 1][player_y] != TILE_WALL) {
                player_x++;
            }
            break;
    }
}

// Function to check if the player has won
int check_win() {
    return player_x == GOAL_X && player_y == GOAL_Y;
}

// Function to play the game
void play_game() {
    // Initialize the game board
    init_board();

    // Print the game board
    print_board();

    // Get the player's input
    char input;

    // While the player has not won
    while (!check_win()) {
        // Get the player's input
        input = get_input();

        // Move the player
        move_player(input);

        // Print the game board
        print_board();
    }

    // The player has won
    printf("You win!\n");
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}