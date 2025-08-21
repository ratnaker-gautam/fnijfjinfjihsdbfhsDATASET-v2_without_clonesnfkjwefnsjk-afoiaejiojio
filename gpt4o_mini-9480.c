//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int width, height;
} Room;

typedef struct {
    char grid[HEIGHT][WIDTH];
} GameMap;

void initialize_map(GameMap *map) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map->grid[y][x] = '#'; // Fill the map with walls
        }
    }
}

bool is_room_valid(GameMap *map, Room *room) {
    for (int y = room->position.y; y < room->position.y + room->height; y++) {
        for (int x = room->position.x; x < room->position.x + room->width; x++) {
            if (map->grid[y][x] != '#') {
                return false; // Room overlaps with an existing area
            }
        }
    }
    return true;
}

void create_room(GameMap *map, Room *room) {
    for (int y = room->position.y; y < room->position.y + room->height; y++) {
        for (int x = room->position.x; x < room->position.x + room->width; x++) {
            map->grid[y][x] = '.'; // Free space for the room
        }
    }
}

void generate_rooms(GameMap *map) {
    Room rooms[MAX_ROOMS];
    int room_count = 0;

    while (room_count < MAX_ROOMS) {
        Room new_room;
        new_room.width = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        new_room.height = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        new_room.position.x = rand() % (WIDTH - new_room.width - 1) + 1;
        new_room.position.y = rand() % (HEIGHT - new_room.height - 1) + 1;

        if (is_room_valid(map, &new_room)) {
            create_room(map, &new_room);
            rooms[room_count++] = new_room;
        }
    }
}

void print_map(GameMap *map) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(map->grid[y][x]);
        }
        putchar('\n');
    }
}

void place_player(GameMap *map, Position *player) {
    do {
        player->x = rand() % (WIDTH - 2) + 1;
        player->y = rand() % (HEIGHT - 2) + 1;
    } while (map->grid[player->y][player->x] != '.'); // Ensure player is placed in an empty space
}

int main() {
    srand(time(NULL)); // Seed random number generator

    GameMap map;
    initialize_map(&map);
    generate_rooms(&map);

    Position player;
    place_player(&map, &player);

    map.grid[player.y][player.x] = '@'; // Represent player with '@'

    print_map(&map);

    while (true) {
        char command;
        printf("Move (WASD), 'Q' to quit: ");
        scanf(" %c", &command);

        int new_x = player.x;
        int new_y = player.y;

        switch (command) {
            case 'w':
                new_y--;
                break;
            case 's':
                new_y++;
                break;
            case 'a':
                new_x--;
                break;
            case 'd':
                new_x++;
                break;
            case 'q':
                return 0;
            default:
                printf("Invalid command!\n");
                continue;
        }

        if (new_x >= 1 && new_x < WIDTH - 1 && new_y >= 1 && new_y < HEIGHT - 1
            && map.grid[new_y][new_x] == '.') {
            map.grid[player.y][player.x] = '.'; // Move player to new location
            player.x = new_x;
            player.y = new_y;
            map.grid[player.y][player.x] = '@'; // Update player position on map
        } else {
            printf("You can't move there!\n");
        }

        print_map(&map);
    }

    return 0;
}