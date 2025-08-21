//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define MAX_ROOM_SIZE 5
#define MIN_ROOM_SIZE 3
#define PLAYER_SYMBOL '@'
#define EMPTY_SYMBOL '.'
#define WALL_SYMBOL '#'
#define MAX_ENEMIES 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
} Entity;

typedef struct {
    Position top_left;
    Position bottom_right;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Entity player;
Entity enemies[MAX_ENEMIES];

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = EMPTY_SYMBOL;
        }
    }
    for (int y = 0; y < MAP_HEIGHT; y++) {
        map[y][0] = WALL_SYMBOL;
        map[y][MAP_WIDTH - 1] = WALL_SYMBOL;
    }
    for (int x = 0; x < MAP_WIDTH; x++) {
        map[0][x] = WALL_SYMBOL;
        map[MAP_HEIGHT - 1][x] = WALL_SYMBOL;
    }
}

Room create_room() {
    Room room;
    room.top_left.x = rand() % (MAP_WIDTH - MAX_ROOM_SIZE - 1) + 1;
    room.top_left.y = rand() % (MAP_HEIGHT - MAX_ROOM_SIZE - 1) + 1;
    room.bottom_right.x = room.top_left.x + (rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE + 1) + MIN_ROOM_SIZE);
    room.bottom_right.y = room.top_left.y + (rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE + 1) + MIN_ROOM_SIZE);
    return room;
}

int is_room_valid(Room room) {
    for (int y = room.top_left.y; y <= room.bottom_right.y; y++) {
        for (int x = room.top_left.x; x <= room.bottom_right.x; x++) {
            if (map[y][x] != EMPTY_SYMBOL) {
                return 0; // Room overlaps with existing rooms
            }
        }
    }
    return 1; // Room is valid
}

void place_room(Room room) {
    for (int y = room.top_left.y; y <= room.bottom_right.y; y++) {
        for (int x = room.top_left.x; x <= room.bottom_right.x; x++) {
            map[y][x] = EMPTY_SYMBOL;
        }
    }
    // Add walls
    for (int y = room.top_left.y - 1; y <= room.bottom_right.y + 1; y++) {
        for (int x = room.top_left.x - 1; x <= room.bottom_right.x + 1; x++) {
            if (x == room.top_left.x - 1 || x == room.bottom_right.x + 1 || 
                y == room.top_left.y - 1 || y == room.bottom_right.y + 1) {
                map[y][x] = WALL_SYMBOL;
            }
        }
    }
}

void place_player() {
    player.pos.x = MAP_WIDTH / 2;
    player.pos.y = MAP_HEIGHT / 2;
    map[player.pos.y][player.pos.x] = PLAYER_SYMBOL;
}

void place_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].pos.x = rand() % (MAP_WIDTH - 2) + 1;
        enemies[i].pos.y = rand() % (MAP_HEIGHT - 2) + 1;
        enemies[i].symbol = 'E';
        map[enemies[i].pos.y][enemies[i].pos.x] = enemies[i].symbol;
    }
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;
    
    if (map[new_y][new_x] == EMPTY_SYMBOL) {
        map[player.pos.y][player.pos.x] = EMPTY_SYMBOL; // Clear old position
        player.pos.x = new_x;
        player.pos.y = new_y;
        map[player.pos.y][player.pos.x] = PLAYER_SYMBOL; // Set new position
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    
    for (int i = 0; i < NUM_ROOMS; i++) {
        Room room = create_room();
        if (is_room_valid(room)) {
            place_room(room);
        }
    }

    place_player();
    place_enemies();
    
    char input;
    while (1) {
        system("clear");
        print_map();
        printf("Use WASD to move: ");
        scanf(" %c", &input);

        switch (input) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break;  // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break;  // Right
        }
    }

    return 0;
}