//GEMINI-pro DATASET v1.0 Category: Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
char board[HEIGHT][WIDTH];

// The player's position
int player_x, player_y;

// The goal position
int goal_x, goal_y;

// The number of moves the player has made
int moves;

// The main game loop
void game_loop() {
    // Initialize the game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Place the player and goal
    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;
    goal_x = rand() % WIDTH;
    goal_y = rand() % HEIGHT;

    // Set the number of moves to 0
    moves = 0;

    // Game loop
    while (player_x != goal_x || player_y != goal_y) {
        // Draw the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == player_y && j == player_x) {
                    printf("@");
                } else if (i == goal_y && j == goal_x) {
                    printf("G");
                } else {
                    printf("%c", board[i][j]);
                }
            }
            printf("\n");
        }

        // Get the player's input
        char input;
        scanf(" %c", &input);

        // Move the player
        switch (input) {
            case 'w':
                player_y--;
                break;
            case 's':
                player_y++;
                break;
            case 'a':
                player_x--;
                break;
            case 'd':
                player_x++;
                break;
        }

        // Increment the number of moves
        moves++;
    }

    // The player has reached the goal
    printf("You win!\n");
    printf("Number of moves: %d\n", moves);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Run the game loop
    game_loop();

    return 0;
}