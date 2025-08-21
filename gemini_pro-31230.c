//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[HEIGHT][WIDTH];
int player_x, player_y;
int score;
int level;

void init_game() {
    // Initialize the map
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = 0;
        }
    }

    // Place the player in the center of the map
    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;

    // Set the score to 0
    score = 0;

    // Set the level to 1
    level = 1;
}

void draw_map() {
    // Clear the screen
    printf("\033[2J");

    // Draw the map
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (map[i][j] == 0) {
                printf(" ");
            } else if (map[i][j] == 1) {
                printf("#");
            } else if (map[i][j] == 2) {
                printf("O");
            } else if (map[i][j] == 3) {
                printf("X");
            }
        }
        printf("\n");
    }

    // Draw the player
    printf("\033[%d;%dH", player_y + 1, player_x + 1);
    printf("@");

    // Draw the score
    printf("\033[%d;%dH", HEIGHT + 1, 1);
    printf("Score: %d", score);

    // Draw the level
    printf("\033[%d;%dH", HEIGHT + 1, WIDTH - 15);
    printf("Level: %d", level);
}

void move_player(int dx, int dy) {
    // Check if the player is trying to move off the map
    if (player_x + dx < 0 || player_x + dx >= WIDTH || player_y + dy < 0 || player_y + dy >= HEIGHT) {
        return;
    }

    // Check if the player is trying to move into a wall
    if (map[player_y + dy][player_x + dx] == 1) {
        return;
    }

    // Move the player
    player_x += dx;
    player_y += dy;
}

void spawn_enemy() {
    // Get a random position for the enemy
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // Check if the position is already occupied
    while (map[y][x] != 0) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    }

    // Spawn the enemy
    map[y][x] = 2;
}

void move_enemies() {
    // Move each enemy towards the player
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (map[i][j] == 2) {
                int dx = player_x - j;
                int dy = player_y - i;

                // Normalize the direction vector
                int length = sqrt(dx * dx + dy * dy);
                dx /= length;
                dy /= length;

                // Move the enemy
                map[i][j] = 0;
                map[i + dy][j + dx] = 2;
            }
        }
    }
}

void check_collisions() {
    // Check if the player has collided with an enemy
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (map[i][j] == 2 && player_x == j && player_y == i) {
                // The player has collided with an enemy, so they lose a life
                score--;

                // If the player has no more lives, they lose the game
                if (score <= 0) {
                    printf("\033[2J");
                    printf("Game over!\n");
                    exit(0);
                }
            }
        }
    }
}

void update_game() {
    // Move the player
    move_player(0, -1);

    // Spawn an enemy
    if (rand() % 100 < 5) {
        spawn_enemy();
    }

    // Move the enemies
    move_enemies();

    // Check for collisions
    check_collisions();
}

int main() {
    // Initialize the game
    init_game();

    // Game loop
    while (1) {
        // Update the game
        update_game();

        // Draw the map
        draw_map();

        // Get input from the player
        char input = getchar();

        // Quit the game if the player presses q
        if (input == 'q') {
            break;
        }

        // Move the player based on the input
        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
        }
    }

    // Clean up the game
    printf("\033[2J");
    printf("Thanks for playing!\n");

    return 0;
}