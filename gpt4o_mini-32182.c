//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define PLAYER_CHAR '@'
#define WALL_CHAR '#'
#define EMPTY_CHAR '.'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Room rooms[NUM_ROOMS];

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = WALL_CHAR;
        }
    }
}

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int room_intersects(Room new_room) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].width == 0 && rooms[i].height == 0) continue; // Ignore unused room
        if (new_room.position.x < rooms[i].position.x + rooms[i].width &&
            new_room.position.x + new_room.width > rooms[i].position.x &&
            new_room.position.y < rooms[i].position.y + rooms[i].height &&
            new_room.position.y + new_room.height > rooms[i].position.y) {
            return 1; // Intersects
        }
    }
    return 0; // No intersection
}

void place_room(Room new_room) {
    for (int y = new_room.position.y; y < new_room.position.y + new_room.height; y++) {
        for (int x = new_room.position.x; x < new_room.position.x + new_room.width; x++) {
            map[y][x] = EMPTY_CHAR;
        }
    }
    rooms[0] = new_room;  // Only placing one room for simplicity
}

void generate_rooms() {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROOMS; i++) {
        Room new_room;
        new_room.width = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        new_room.height = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        new_room.position.x = rand() % (MAP_WIDTH - new_room.width - 1) + 1;
        new_room.position.y = rand() % (MAP_HEIGHT - new_room.height - 1) + 1;

        if (!room_intersects(new_room)) {
            place_room(new_room);
            rooms[i] = new_room; // Store the room
        }
    }
}

void place_player(Position player_pos) {
    map[player_pos.y][player_pos.x] = PLAYER_CHAR;
}

int main() {
    initialize_map();
    generate_rooms();

    // Set player start position randomly within a room
    int playerRoomIndex = 0; // Choose the first room for simplicity
    Position player_start;
    player_start.x = rooms[playerRoomIndex].position.x + 1;
    player_start.y = rooms[playerRoomIndex].position.y + 1;

    place_player(player_start);

    printf("Dungeon Map:\n");
    draw_map();

    printf("Player starting position: (%d, %d)\n", player_start.x, player_start.y);
    return 0;
}