//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y;
    int width, height;
} Room;

typedef struct {
    char map[MAP_HEIGHT][MAP_WIDTH];
} GameMap;

void initialize_map(GameMap *game_map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            game_map->map[y][x] = '#'; // Wall
        }
    }
}

bool place_room(GameMap *game_map, Room *room) {
    for (int y = 0; y < room->height; y++) {
        for (int x = 0; x < room->width; x++) {
            if (game_map->map[room->y + y][room->x + x] != '#') {
                return false; // Room overlaps with another
            }
        }
    }
    for (int y = 0; y < room->height; y++) {
        for (int x = 0; x < room->width; x++) {
            game_map->map[room->y + y][room->x + x] = '.'; // Floor
        }
    }
    return true;
}

void generate_rooms(GameMap *game_map) {
    Room rooms[MAX_ROOMS];
    int room_count = 0;

    while (room_count < MAX_ROOMS) {
        Room new_room;
        new_room.width = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        new_room.height = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        new_room.x = rand() % (MAP_WIDTH - new_room.width - 1);
        new_room.y = rand() % (MAP_HEIGHT - new_room.height - 1);

        if (place_room(game_map, &new_room)) {
            rooms[room_count] = new_room;
            room_count++;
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

void place_player(GameMap *game_map, int *player_x, int *player_y) {
    *player_x = rand() % (MAP_WIDTH - 1);
    *player_y = rand() % (MAP_HEIGHT - 1);
    while (game_map->map[*player_y][*player_x] != '.') {
        *player_x = rand() % (MAP_WIDTH - 1);
        *player_y = rand() % (MAP_HEIGHT - 1);
    }
    game_map->map[*player_y][*player_x] = '@'; // Player
}

void move_player(GameMap *game_map, int *player_x, int *player_y, char direction) {
    int new_x = *player_x, new_y = *player_y;

    switch (direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
    }

    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        if (game_map->map[new_y][new_x] == '.' || game_map->map[new_y][new_x] == '#') {
            game_map->map[*player_y][*player_x] = '.'; // Empty previous position
            *player_x = new_x;
            *player_y = new_y;
            game_map->map[*player_y][*player_x] = '@'; // New player position
        }
    }
}

int main() {
    srand(time(NULL));
    GameMap game_map;
    int player_x, player_y;
    
    initialize_map(&game_map);
    generate_rooms(&game_map);
    place_player(&game_map, &player_x, &player_y);
    
    char command;
    while (true) {
        display_map(&game_map);
        printf("Move (w/a/s/d) or quit (q): ");
        scanf(" %c", &command);
        
        if (command == 'q') {
            break;
        }
        move_player(&game_map, &player_x, &player_y, command);
    }
    
    return 0;
}