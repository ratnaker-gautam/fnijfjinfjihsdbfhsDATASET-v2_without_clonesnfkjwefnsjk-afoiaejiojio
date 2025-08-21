//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the game board
    char board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Place the player in the center of the board
    int player_x = WIDTH / 2;
    int player_y = HEIGHT / 2;
    board[player_y][player_x] = '@';

    // Create the goal
    int goal_x = rand() % WIDTH;
    int goal_y = rand() % HEIGHT;
    board[goal_y][goal_x] = '*';

    // Main game loop
    while (1) {
        // Display the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        // Get the player's input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                if (player_y > 0) {
                    board[player_y][player_x] = ' ';
                    player_y--;
                    board[player_y][player_x] = '@';
                }
                break;
            case 's':
                if (player_y < HEIGHT - 1) {
                    board[player_y][player_x] = ' ';
                    player_y++;
                    board[player_y][player_x] = '@';
                }
                break;
            case 'a':
                if (player_x > 0) {
                    board[player_y][player_x] = ' ';
                    player_x--;
                    board[player_y][player_x] = '@';
                }
                break;
            case 'd':
                if (player_x < WIDTH - 1) {
                    board[player_y][player_x] = ' ';
                    player_x++;
                    board[player_y][player_x] = '@';
                }
                break;
            case 'q':
                return 0;
        }

        // Check if the player has reached the goal
        if (player_x == goal_x && player_y == goal_y) {
            printf("You win!\n");
            return 0;
        }
    }

    return 0;
}