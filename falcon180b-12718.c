//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the map
#define MAP_WIDTH 50
#define MAP_HEIGHT 30
#define MAX_ROOMS 30

// Define the types of rooms
#define ROOM_TYPE_EMPTY 0
#define ROOM_TYPE_ENEMY 1
#define ROOM_TYPE_ITEM 2

// Define the structure of a room
typedef struct {
    int x;
    int y;
    int type;
} Room;

// Define the structure of the map
typedef struct {
    Room rooms[MAX_ROOMS];
    int num_rooms;
} Map;

// Function to generate a random number within a range
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random map
void generate_map(Map* map) {
    int i;
    for (i = 0; i < MAP_HEIGHT; i++) {
        map->rooms[i].x = rand_range(0, MAP_WIDTH);
        map->rooms[i].y = i;
        map->rooms[i].type = ROOM_TYPE_EMPTY;
    }
}

// Function to generate a random enemy
void generate_enemy(Map* map, int room_index) {
    map->rooms[room_index].type = ROOM_TYPE_ENEMY;
}

// Function to generate a random item
void generate_item(Map* map, int room_index) {
    map->rooms[room_index].type = ROOM_TYPE_ITEM;
}

// Function to generate a random map with enemies and items
void generate_random_map(Map* map) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        int room_index = rand_range(0, MAP_HEIGHT - 1);
        if (map->rooms[room_index].type == ROOM_TYPE_EMPTY) {
            if (rand() % 2 == 0) {
                generate_enemy(map, room_index);
            } else {
                generate_item(map, room_index);
            }
        }
    }
}

int main() {
    Map map;
    generate_map(&map);
    generate_random_map(&map);

    // Print the map
    printf("Map:\n");
    int i;
    for (i = 0; i < MAP_HEIGHT; i++) {
        printf("  ");
        if (map.rooms[i].type == ROOM_TYPE_EMPTY) {
            printf(".");
        } else if (map.rooms[i].type == ROOM_TYPE_ENEMY) {
            printf("E");
        } else if (map.rooms[i].type == ROOM_TYPE_ITEM) {
            printf("I");
        }
        printf("\n");
    }

    return 0;
}