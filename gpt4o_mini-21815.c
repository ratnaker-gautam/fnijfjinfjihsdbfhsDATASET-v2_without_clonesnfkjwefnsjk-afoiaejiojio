//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define EMPTY '.'
#define WALL '#'
#define PLAYER 'P'
#define ENEMY 'E'
#define NUM_ENEMIES 3

typedef struct {
    int x, y;
} Position;

char map[MAP_HEIGHT][MAP_WIDTH];
Position player;
Position enemies[NUM_ENEMIES];

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) {
                map[y][x] = WALL; // Set walls
            } else {
                map[y][x] = EMPTY; // Set empty spaces
            }
        }
    }
}

void place_player() {
    player.x = rand() % (MAP_WIDTH - 2) + 1; // Random x within bounds
    player.y = rand() % (MAP_HEIGHT - 2) + 1; // Random y within bounds
    map[player.y][player.x] = PLAYER; // Place player on map
}

void place_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        do {
            enemies[i].x = rand() % (MAP_WIDTH - 2) + 1; // Random x within bounds
            enemies[i].y = rand() % (MAP_HEIGHT - 2) + 1; // Random y within bounds
        } while (map[enemies[i].y][enemies[i].x] != EMPTY || 
                 (enemies[i].x == player.x && enemies[i].y == player.y)); // Avoid player
        map[enemies[i].y][enemies[i].x] = ENEMY; // Place enemy
    }
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

void move_player(int new_x, int new_y) {
    if (map[new_y][new_x] != WALL) {
        map[player.y][player.x] = EMPTY; // Leave empty space
        player.x = new_x; // Update player position
        player.y = new_y;
        map[player.y][player.x] = PLAYER; // Place player on new position
    }
}

void process_input() {
    char input;
    printf("Move (WASD): ");
    scanf(" %c", &input);
    
    switch (input) {
        case 'w': move_player(player.x, player.y - 1); break;
        case 's': move_player(player.x, player.y + 1); break;
        case 'a': move_player(player.x - 1, player.y); break;
        case 'd': move_player(player.x + 1, player.y); break;
        default: printf("Invalid input.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    initialize_map();
    place_player();
    place_enemies();

    while (1) {
        print_map();
        process_input();
    }

    return 0;
}