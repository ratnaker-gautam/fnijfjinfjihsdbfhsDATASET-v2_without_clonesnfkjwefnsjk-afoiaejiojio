//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the dungeon
#define MAX_ROWS 20
#define MAX_COLS 40

// Define the tile types
#define TILE_WALL '#'
#define TILE_FLOOR '.'
#define TILE_DOOR '+'

// Define the structure for a tile
typedef struct {
    char symbol;
    int visited;
} Tile;

// Define the structure for a room
typedef struct {
    int x, y;
    int width, height;
} Room;

// Function to initialize the dungeon with walls
void initialize_dungeon(Tile dungeon[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            dungeon[i][j].symbol = TILE_WALL;
            dungeon[i][j].visited = 0;
        }
    }
}

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random room
Room generate_room(int min_size, int max_size) {
    Room room;
    room.x = rand_range(0, MAX_ROWS - max_size);
    room.y = rand_range(0, MAX_COLS - max_size);
    room.width = rand_range(min_size, max_size);
    room.height = rand_range(min_size, max_size);
    return room;
}

// Function to carve a room into the dungeon
void carve_room(Tile dungeon[MAX_ROWS][MAX_COLS], Room room) {
    int i, j;
    for (i = room.y; i < room.y + room.height; i++) {
        for (j = room.x; j < room.x + room.width; j++) {
            if (i >= 0 && i < MAX_ROWS && j >= 0 && j < MAX_COLS) {
                dungeon[i][j].symbol = TILE_FLOOR;
            }
        }
    }
}

// Function to place doors between rooms
void place_doors(Tile dungeon[MAX_ROWS][MAX_COLS], Room room1, Room room2) {
    int door_x, door_y;
    if (room1.x < room2.x) {
        door_x = room1.x + room1.width - 1;
        door_y = rand_range(room1.y, room1.y + room1.height - 1);
    } else if (room1.x > room2.x) {
        door_x = rand_range(room2.x, room2.x + room2.width - 1);
        door_y = room2.y + room2.height - 1;
    } else if (room1.y < room2.y) {
        door_x = rand_range(room1.x, room1.x + room1.width - 1);
        door_y = rand_range(room1.y, room1.y + room1.height - 1);
    } else {
        door_x = rand_range(room2.x, room2.x + room2.width - 1);
        door_y = rand_range(room2.y, room2.y + room2.height - 1);
    }
    dungeon[door_x][door_y].symbol = TILE_DOOR;
}

// Function to generate a random dungeon
void generate_dungeon(Tile dungeon[MAX_ROWS][MAX_COLS]) {
    int i;
    initialize_dungeon(dungeon);
    srand(time(NULL));
    for (i = 0; i < 10; i++) {
        Room room = generate_room(3, 7);
        carve_room(dungeon, room);
    }
}

// Function to print the dungeon
void print_dungeon(Tile dungeon[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%c", dungeon[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    Tile dungeon[MAX_ROWS][MAX_COLS];
    generate_dungeon(dungeon);
    print_dungeon(dungeon);
    return 0;
}