//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MAX_SIZE 5
#define ROOM_MIN_SIZE 3

typedef struct {
    int x, y;
    int width, height;
} Room;

typedef struct {
    char map[HEIGHT][WIDTH];
    Room rooms[MAX_ROOMS];
    int room_count;
} GameMap;

void initialize_map(GameMap *game_map) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game_map->map[y][x] = '#'; // wall
        }
    }
    game_map->room_count = 0;
}

void create_room(GameMap *game_map, Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            game_map->map[y][x] = '.'; // floor
        }
    }
    game_map->rooms[game_map->room_count++] = room;
}

int try_create_room(GameMap *game_map, int x, int y, int width, int height) {
    if (x + width >= WIDTH || y + height >= HEIGHT) return 0;

    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            if (game_map->map[i][j] != '#') return 0; // space is not empty
        }
    }

    Room new_room = {x, y, width, height};
    create_room(game_map, new_room);
    return 1;
}

void place_rooms(GameMap *game_map) {
    srand(time(0));
    for (int i = 0; i < MAX_ROOMS; i++) {
        int width = (rand() % ROOM_MAX_SIZE) + ROOM_MIN_SIZE;
        int height = (rand() % ROOM_MAX_SIZE) + ROOM_MIN_SIZE;
        int x = rand() % (WIDTH - width);
        int y = rand() % (HEIGHT - height);

        try_create_room(game_map, x, y, width, height);
    }
}

void print_map(const GameMap *game_map) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(game_map->map[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    GameMap game_map;
    initialize_map(&game_map);
    place_rooms(&game_map);
    
    print_map(&game_map);

    return 0;
}