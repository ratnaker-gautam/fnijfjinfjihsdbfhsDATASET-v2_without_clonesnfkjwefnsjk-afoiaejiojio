//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_MIN_SIZE 2
#define ROOM_MAX_SIZE 4

typedef struct {
    int x, y;
    int width, height;
} Room;

typedef struct {
    char grid[HEIGHT][WIDTH];
} Map;

void initialize_map(Map *map) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map->grid[y][x] = ' ';
        }
    }
}

void draw_map(Map *map) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(map->grid[y][x]);
        }
        putchar('\n');
    }
}

int can_place_room(Map *map, Room *room) {
    for (int y = 0; y < room->height; y++) {
        for (int x = 0; x < room->width; x++) {
            if (map->grid[room->y + y][room->x + x] != ' ')
                return 0; // Collision
        }
    }
    return 1; // No collision, can place room
}

void place_room(Map *map, Room *room) {
    for (int y = 0; y < room->height; y++) {
        for (int x = 0; x < room->width; x++) {
            map->grid[room->y + y][room->x + x] = '.';
        }
    }
}

void generate_rooms(Map *map) {
    int rooms_created = 0;
    Room rooms[NUM_ROOMS];

    while (rooms_created < NUM_ROOMS) {
        Room new_room;
        new_room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        new_room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        new_room.x = rand() % (WIDTH - new_room.width);
        new_room.y = rand() % (HEIGHT - new_room.height);

        if (can_place_room(map, &new_room)) {
            place_room(map, &new_room);
            rooms[rooms_created++] = new_room;
        }
    }
}

void connect_rooms(Map *map, Room *room1, Room *room2) {
    int x1 = room1->x + room1->width / 2;
    int y1 = room1->y + room1->height / 2;
    int x2 = room2->x + room2->width / 2;
    int y2 = room2->y + room2->height / 2;

    while (x1 != x2 || y1 != y2) {
        if (x1 < x2) {
            map->grid[y1][x1++] = '#';
        } else if (x1 > x2) {
            map->grid[y1][x1--] = '#';
        } else if (y1 < y2) {
            map->grid[y1++][x1] = '#';
        } else if (y1 > y2) {
            map->grid[y1--][x1] = '#';
        }
    }
}

void generate_map(Map *map) {
    generate_rooms(map);
    
    // Connect rooms
    for (int i = 0; i < NUM_ROOMS - 1; i++) {
        connect_rooms(map, &map->grid[i], &map->grid[i + 1]);
    }
}

int main() {
    srand(time(NULL));
    Map map;
    initialize_map(&map);
    generate_map(&map);
    draw_map(&map);
    return 0;
}