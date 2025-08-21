//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_TREASURES 5
#define NUM_MONSTERS 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
} Entity;

void generate_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '.';
        }
    }
}

void place_entity(char map[MAP_HEIGHT][MAP_WIDTH], Entity entity) {
    if (map[entity.pos.y][entity.pos.x] == '.') {
        map[entity.pos.y][entity.pos.x] = entity.symbol;
    }
}

Position get_random_position() {
    Position p;
    p.x = rand() % MAP_WIDTH;
    p.y = rand() % MAP_HEIGHT;
    return p;
}

void display_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    printf("\n=== Map ===\n");
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
    printf("==========\n");
}

int main() {
    srand(time(NULL));
    char map[MAP_HEIGHT][MAP_WIDTH];
    generate_map(map);

    // Place Player
    Entity player = {{1, 1}, '@'};
    place_entity(map, player);

    // Place Treasures
    for (int i = 0; i < NUM_TREASURES; i++) {
        Entity treasure = {get_random_position(), '$'};
        place_entity(map, treasure);
    }

    // Place Monsters
    for (int i = 0; i < NUM_MONSTERS; i++) {
        Entity monster = {get_random_position(), 'M'};
        place_entity(map, monster);
    }

    display_map(map);

    while (1) {
        char move;
        printf("Move (W/A/S/D): ");
        scanf(" %c", &move);

        // Clear Player Current Position
        map[player.pos.y][player.pos.x] = '.';

        // Update Player Position
        if (move == 'W' || move == 'w') player.pos.y = (player.pos.y > 0) ? player.pos.y - 1 : player.pos.y;
        else if (move == 'S' || move == 's') player.pos.y = (player.pos.y < MAP_HEIGHT - 1) ? player.pos.y + 1 : player.pos.y;
        else if (move == 'A' || move == 'a') player.pos.x = (player.pos.x > 0) ? player.pos.x - 1 : player.pos.x;
        else if (move == 'D' || move == 'd') player.pos.x = (player.pos.x < MAP_WIDTH - 1) ? player.pos.x + 1 : player.pos.x;

        // Ensure player position remains within bounds
        if (map[player.pos.y][player.pos.x] != '.') {
            printf("You hit something! Try a different direction!\n");
            player.pos.x = (player.pos.x < MAP_WIDTH - 1) ? player.pos.x - 1 : player.pos.x;
        }

        // Place Player in New Position
        place_entity(map, player);
        display_map(map);
    }

    return 0;
}