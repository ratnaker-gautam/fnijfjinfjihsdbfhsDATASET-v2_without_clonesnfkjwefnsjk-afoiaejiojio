//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the player's position
int player_x = 5, player_y = 5;

// Define the goal position
int goal_x = 9, goal_y = 9;

// Define the obstacles
int obstacles[BOARD_SIZE][BOARD_SIZE] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

// Define the game state
int game_state = 0; // 0 = ongoing, 1 = win, 2 = lose

// Define the function to print the game board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i == player_x && j == player_y) {
                printf("P");
            } else if (i == goal_x && j == goal_y) {
                printf("G");
            } else if (obstacles[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Define the function to move the player
void move_player(char direction) {
    switch (direction) {
        case 'w':
            if (player_x > 0 && obstacles[player_x - 1][player_y] == 0) {
                player_x--;
            }
            break;
        case 'a':
            if (player_y > 0 && obstacles[player_x][player_y - 1] == 0) {
                player_y--;
            }
            break;
        case 's':
            if (player_x < BOARD_SIZE - 1 && obstacles[player_x + 1][player_y] == 0) {
                player_x++;
            }
            break;
        case 'd':
            if (player_y < BOARD_SIZE - 1 && obstacles[player_x][player_y + 1] == 0) {
                player_y++;
            }
            break;
    }
}

// Define the function to check the game state
void check_game_state() {
    if (player_x == goal_x && player_y == goal_y) {
        game_state = 1;
    } else if (obstacles[player_x][player_y] == 1) {
        game_state = 2;
    }
}

// Define the main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the obstacles
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (rand() % 10 < 2) {
                obstacles[i][j] = 1;
            }
        }
    }

    // Print the welcome message
    printf("Welcome to the Maze Game!\n");
    printf("Your goal is to reach the green 'G' square.\n");
    printf("Use the 'w', 'a', 's', and 'd' keys to move.\n");
    printf("Avoid the red 'X' squares.\n");
    printf("\n");

    // Print the game board
    print_board();

    // Main game loop
    while (game_state == 0) {
        // Get the player's input
        char direction;
        scanf(" %c", &direction);

        // Move the player
        move_player(direction);

        // Check the game state
        check_game_state();

        // Print the game board
        print_board();
    }

    // Print the game over message
    if (game_state == 1) {
        printf("Congratulations! You won the game.\n");
    } else if (game_state == 2) {
        printf("Game over! You hit an obstacle.\n");
    }

    return 0;
}