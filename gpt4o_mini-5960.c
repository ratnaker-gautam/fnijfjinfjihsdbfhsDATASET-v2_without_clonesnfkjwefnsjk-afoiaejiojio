//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20
#define MAX_ROOMS 10
#define ROOM_MAX_SIZE 6
#define ROOM_MIN_SIZE 4
#define TILE_FLOOR '.'
#define TILE_WALL '#'

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

typedef struct {
    char map[MAP_HEIGHT][MAP_WIDTH];
    Room rooms[MAX_ROOMS];
    int room_count;
} GameMap;

void initialize_map(GameMap *game_map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            game_map->map[y][x] = TILE_WALL;
        }
    }
    game_map->room_count = 0;
}

int can_place_room(GameMap *game_map, int room_width, int room_height, int start_x, int start_y) {
    for (int y = start_y; y < start_y + room_height; y++) {
        for (int x = start_x; x < start_x + room_width; x++) {
            if (game_map->map[y][x] == TILE_FLOOR) {
                return 0; // Collision with existing room
            }
        }
    }
    return 1; // Room can be placed
}

void place_room(GameMap *game_map, int start_x, int start_y, int room_width, int room_height) {
    Room new_room = {start_x, start_y, room_width, room_height};
    game_map->rooms[game_map->room_count++] = new_room;

    for (int y = start_y; y < start_y + room_height; y++) {
        for (int x = start_x; x < start_x + room_width; x++) {
            game_map->map[y][x] = TILE_FLOOR;
        }
    }
}

void create_rooms(GameMap *game_map) {
    srand(time(NULL));
    while (game_map->room_count < MAX_ROOMS) {
        int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int x = rand() % (MAP_WIDTH - width - 1) + 1;
        int y = rand() % (MAP_HEIGHT - height - 1) + 1;

        if (can_place_room(game_map, width, height, x, y)) {
            place_room(game_map, x, y, width, height);
        }
    }
}

void display_map(GameMap *game_map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(game_map->map[y][x]);
        }
        putchar('\n');
    }
}

char get_random_monster() {
    const char monsters[] = {'G', 'S', 'O'}; // Goblin, Slime, Orc
    return monsters[rand() % (sizeof(monsters) - 1)];
}

void spawn_monsters(GameMap *game_map) {
    for (int i = 0; i < game_map->room_count; i++) {
        Room room = game_map->rooms[i];
        int monster_count = rand() % (room.width * room.height / 4) + 1; // random number of monsters

        for (int j = 0; j < monster_count; j++) {
            int mx = rand() % room.width + room.x;
            int my = rand() % room.height + room.y;

            // Ensure not to overwrite floors
            if (game_map->map[my][mx] == TILE_FLOOR) {
                game_map->map[my][mx] = get_random_monster();
            }
        }
    }
}

int main() {
    GameMap game_map;
    initialize_map(&game_map);
    create_rooms(&game_map);
    spawn_monsters(&game_map);
    display_map(&game_map);

    return 0;
}