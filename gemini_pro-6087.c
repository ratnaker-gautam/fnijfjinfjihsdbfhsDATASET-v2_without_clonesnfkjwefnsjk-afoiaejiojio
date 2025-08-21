//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Create the player's spaceship
    int player_x = WIDTH / 2;
    int player_y = HEIGHT - 1;
    board[player_y][player_x] = '^';

    // Create the enemy spaceships
    int num_enemies = 10;
    int enemies[num_enemies][2];
    for (int i = 0; i < num_enemies; i++) {
        enemies[i][0] = rand() % WIDTH;
        enemies[i][1] = rand() % (HEIGHT - 1);
        board[enemies[i][1]][enemies[i][0]] = 'v';
    }

    // Main game loop
    while (1) {
        // Display the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        // Get player input
        char input = getchar();

        // Move the player's spaceship
        switch (input) {
            case 'a':
                if (player_x > 0) {
                    board[player_y][player_x] = ' ';
                    player_x--;
                    board[player_y][player_x] = '^';
                }
                break;
            case 'd':
                if (player_x < WIDTH - 1) {
                    board[player_y][player_x] = ' ';
                    player_x++;
                    board[player_y][player_x] = '^';
                }
                break;
            case 'w':
                if (player_y > 0) {
                    board[player_y][player_x] = ' ';
                    player_y--;
                    board[player_y][player_x] = '^';
                }
                break;
            case 's':
                if (player_y < HEIGHT - 1) {
                    board[player_y][player_x] = ' ';
                    player_y++;
                    board[player_y][player_x] = '^';
                }
                break;
            case 'q':
                return 0;
        }

        // Move the enemy spaceships
        for (int i = 0; i < num_enemies; i++) {
            if (enemies[i][1] < HEIGHT - 1) {
                board[enemies[i][1]][enemies[i][0]] = ' ';
                enemies[i][1]++;
                board[enemies[i][1]][enemies[i][0]] = 'v';
            } else {
                enemies[i][1] = 0;
                enemies[i][0] = rand() % WIDTH;
                board[enemies[i][1]][enemies[i][0]] = 'v';
            }
        }

        // Check for collisions
        for (int i = 0; i < num_enemies; i++) {
            if (enemies[i][0] == player_x && enemies[i][1] == player_y) {
                printf("You lose!\n");
                return 0;
            }
        }
    }

    return 0;
}