//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 80
#define HEIGHT 25

// Types
typedef struct {
    int x;
    int y;
    char symbol;
} Entity;

// Functions
void init_rng();
void generate_map();
void print_map();
void move_player(Entity *player, int dx, int dy);

// Global variables
Entity player;
char map[WIDTH][HEIGHT];

// Main function
int main() {
    // Seed the random number generator
    init_rng();

    // Generate the map
    generate_map();

    // Print the map
    print_map();

    // Get the player's input
    char input;
    while ((input = getchar()) != 'q') {
        // Move the player
        switch (input) {
            case 'h':
                move_player(&player, -1, 0);
                break;
            case 'j':
                move_player(&player, 0, 1);
                break;
            case 'k':
                move_player(&player, 0, -1);
                break;
            case 'l':
                move_player(&player, 1, 0);
                break;
        }

        // Print the map
        print_map();
    }

    return 0;
}

// Initialize the random number generator
void init_rng() {
    srand(time(NULL));
}

// Generate the map
void generate_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[x][y] = (rand() % 100) < 50 ? '#' : '.';
        }
    }

    // Place the player
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.symbol = '@';
}

// Print the map
void print_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(map[x][y]);
        }
        putchar('\n');
    }
}

// Move the player
void move_player(Entity *player, int dx, int dy) {
    if (player->x + dx >= 0 && player->x + dx < WIDTH && player->y + dy >= 0 && player->y + dy < HEIGHT && map[player->x + dx][player->y + dy] != '#') {
        player->x += dx;
        player->y += dy;
    }
}