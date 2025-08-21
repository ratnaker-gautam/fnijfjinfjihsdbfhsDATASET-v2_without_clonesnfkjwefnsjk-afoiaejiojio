//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 24

typedef struct {
    int x;
    int y;
    char symbol;
} Entity;

Entity player;
char map[MAP_HEIGHT][MAP_WIDTH];

void init_game() {
    // Initialize the player
    player.x = MAP_WIDTH / 2;
    player.y = MAP_HEIGHT / 2;
    player.symbol = '@';

    // Initialize the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '.';
        }
    }

    // Generate the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (rand() % 100 < 20) {
                map[i][j] = '#';
            }
        }
    }
}

void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void update_player(char input) {
    switch (input) {
        case 'w':
            player.y--;
            break;
        case 's':
            player.y++;
            break;
        case 'a':
            player.x--;
            break;
        case 'd':
            player.x++;
            break;
    }

    // Clamp the player's position to the map
    player.x = fmin(fmax(player.x, 0), MAP_WIDTH - 1);
    player.y = fmin(fmax(player.y, 0), MAP_HEIGHT - 1);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game
    init_game();

    // Game loop
    while (1) {
        // Draw the map
        draw_map();

        // Get the player's input
        char input = getchar();

        // Update the player's position
        update_player(input);
    }

    return 0;
}