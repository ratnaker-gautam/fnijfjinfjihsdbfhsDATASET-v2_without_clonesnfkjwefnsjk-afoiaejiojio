//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: distributed
#include <stdio.h>
#include <stdlib.h> // for malloc
#include <time.h>   // for time()

// world dimension
#define WORLD_WIDTH 80
#define WORLD_HEIGHT 25

// player position
int player_x, player_y;

// world
char world[WORLD_HEIGHT][WORLD_WIDTH];

// dungeon generator function
void generate_dungeon() {
    // seed random number generator
    srand(time(NULL));

    // generate world
    for (int y = 0; y < WORLD_HEIGHT; y++) {
        for (int x = 0; x < WORLD_WIDTH; x++) {
            // generate walls around the edge
            if (x == 0 || y == 0 || x == WORLD_WIDTH - 1 || y == WORLD_HEIGHT - 1) {
                world[y][x] = '#';
            } else {
                // generate floor with 10% chance of wall
                if (rand() % 10 == 0) {
                    world[y][x] = '#';
                } else {
                    world[y][x] = '.';
                }
            }
        }
    }

    // generate player in random position
    player_x = rand() % (WORLD_WIDTH - 2) + 1;
    player_y = rand() % (WORLD_HEIGHT - 2) + 1;
}

int main() {
    // initialize random number generator
    srand(time(NULL));

    // generate dungeon
    generate_dungeon();

    // game loop
    while (1) {
        // render world
        for (int y = 0; y < WORLD_HEIGHT; y++) {
            for (int x = 0; x < WORLD_WIDTH; x++) {
                if (x == player_x && y == player_y) {
                    printf("@");
                } else {
                    printf("%c", world[y][x]);
                }
            }
            printf("\n");
        }

        // get player input
        char input = getchar();

        // move player
        switch (input) {
            case 'w':
                if (world[player_y - 1][player_x] == '.') {
                    player_y--;
                }
                break;
            case 's':
                if (world[player_y + 1][player_x] == '.') {
                    player_y++;
                }
                break;
            case 'a':
                if (world[player_y][player_x - 1] == '.') {
                    player_x--;
                }
                break;
            case 'd':
                if (world[player_y][player_x + 1] == '.') {
                    player_x++;
                }
                break;
        }
    }

    return 0;
}