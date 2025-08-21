//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  80
#define HEIGHT 25

// The player's position.
int player_x, player_y;

// The level map.
char map[HEIGHT][WIDTH];

// The list of monsters.
struct monster {
    int x, y;
    char symbol;
    int health;
};
struct monster monsters[10];

// Function to generate a new level.
void generate_level() {
    // Fill the map with empty spaces.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = ' ';
        }
    }

    // Place the player in the middle of the map.
    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;

    // Create some monsters.
    for (int i = 0; i < 10; i++) {
        monsters[i].x = rand() % WIDTH;
        monsters[i].y = rand() % HEIGHT;
        monsters[i].symbol = 'M';
        monsters[i].health = 10;
    }

    // Place some walls around the map.
    for (int y = 0; y < HEIGHT; y++) {
        map[y][0] = '#';
        map[y][WIDTH - 1] = '#';
    }
    for (int x = 0; x < WIDTH; x++) {
        map[0][x] = '#';
        map[HEIGHT - 1][x] = '#';
    }
}

// Function to draw the game.
void draw_game() {
    // Clear the screen.
    system("clear");

    // Draw the map.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }

    // Draw the player.
    map[player_y][player_x] = '@';

    // Draw the monsters.
    for (int i = 0; i < 10; i++) {
        map[monsters[i].y][monsters[i].x] = monsters[i].symbol;
    }
}

// Function to handle input from the player.
void handle_input() {
    // Get a key from the player.
    char key = getchar();

    // Move the player based on the key.
    switch (key) {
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
}

// Function to update the game.
void update_game() {
    // Move the monsters.
    for (int i = 0; i < 10; i++) {
        monsters[i].x += rand() % 3 - 1;
        monsters[i].y += rand() % 3 - 1;

        // Check if the monster has collided with the player.
        if (monsters[i].x == player_x && monsters[i].y == player_y) {
            // The player has been hit by a monster!
            printf("You have been hit by a monster!\n");
            exit(0);
        }
    }
}

// Main game loop.
int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Generate the first level.
    generate_level();

    // Draw the game.
    draw_game();

    // Main game loop.
    while (1) {
        // Handle input from the player.
        handle_input();

        // Update the game.
        update_game();

        // Draw the game.
        draw_game();
    }

    return 0;
}