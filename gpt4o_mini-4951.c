//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_TREASURES 5
#define NUM_MONSTERS 3

typedef enum { EMPTY, PLAYER, TREASURE, MONSTER } Cell;

typedef struct {
    int x, y;
} Position;

void initialize_map(Cell map[MAP_HEIGHT][MAP_WIDTH], Position *player) {
    // Fill map with empty cells
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = EMPTY;
        }
    }

    // Place the player
    player->x = MAP_WIDTH / 2;
    player->y = MAP_HEIGHT / 2;
    map[player->y][player->x] = PLAYER;

    // Randomly place treasures
    for (int i = 0; i < NUM_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x] != EMPTY);  // keep looking until we find an empty spot
        
        map[y][x] = TREASURE;
    }

    // Randomly place monsters
    for (int i = 0; i < NUM_MONSTERS; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x] != EMPTY);  // keep looking until we find an empty spot
        
        map[y][x] = MONSTER;
    }
}

void print_map(Cell map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            switch (map[y][x]) {
                case EMPTY:   putchar('.'); break;
                case PLAYER:  putchar('@'); break;
                case TREASURE: putchar('$'); break;
                case MONSTER: putchar('M'); break;
            }
        }
        putchar('\n');
    }
}

void move_player(Position *player, Cell map[MAP_HEIGHT][MAP_WIDTH], int dx, int dy) {
    int new_x = player->x + dx;
    int new_y = player->y + dy;

    // Check for boundaries
    if (new_x < 0 || new_x >= MAP_WIDTH || new_y < 0 || new_y >= MAP_HEIGHT) {
        return; // Out of bounds
    }

    // Check what is at the new position
    if (map[new_y][new_x] == EMPTY || map[new_y][new_x] == TREASURE) {
        map[player->y][player->x] = EMPTY; // Leave the current position
        player->x = new_x;
        player->y = new_y;
        map[new_y][new_x] = PLAYER; // Move player to the new position
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Cell map[MAP_HEIGHT][MAP_WIDTH];
    Position player;

    initialize_map(map, &player);

    while (1) {
        printf("\033[H\033[J"); // Clear the screen
        print_map(map);

        char input;
        printf("Controls: (W) Up, (A) Left, (S) Down, (D) Right, (Q) Quit\n");
        input = getchar();
        while (getchar() != '\n'); // Clear input buffer

        switch (input) {
            case 'w': move_player(&player, map, 0, -1); break;
            case 's': move_player(&player, map, 0, 1); break;
            case 'a': move_player(&player, map, -1, 0); break;
            case 'd': move_player(&player, map, 1, 0); break;
            case 'q': printf("Exiting game...\n"); return 0;
            default: printf("Unknown command! Use W, A, S, D to move.\n"); break;
        }
        
        // Check for treasures collected
        if (map[player.y][player.x] == TREASURE) {
            printf("You found a treasure!\n");
            map[player.y][player.x] = PLAYER; // Remove treasure after collecting
        }

        // Just for pacing
        usleep(500000); // Sleep for half a second
    }

    return 0;
}