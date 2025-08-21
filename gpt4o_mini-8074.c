//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define EMPTY '.'
#define WALL '#'
#define PLAYER '@'
#define NUM_ITEMS 3
#define ITEM '!"

typedef struct {
    int x, y, width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x, player_y;

void initialize_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = EMPTY;
        }
    }
}

void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
}

Room create_room() {
    Room room;
    room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.x = rand() % (MAP_WIDTH - room.width - 1) + 1;
    room.y = rand() % (MAP_HEIGHT - room.height - 1) + 1;
    return room;
}

int can_place_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            if (map[y][x] != EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void place_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            map[y][x] = EMPTY;
        }
    }
}

void generate_dungeon() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        Room room;
        do {
            room = create_room();
        } while (!can_place_room(room));
        place_room(room);
    }
}

void place_player() {
    player_x = rand() % (MAP_WIDTH - 2) + 1;
    player_y = rand() % (MAP_HEIGHT - 2) + 1;
    map[player_y][player_x] = PLAYER;
}

void move_player(int dx, int dy) {
    if (map[player_y + dy][player_x + dx] == EMPTY) {
        map[player_y][player_x] = EMPTY;
        player_x += dx;
        player_y += dy;
        map[player_y][player_x] = PLAYER;
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    generate_dungeon();
    place_player();
    
    char command;
    while (1) {
        draw_map();
        printf("W/A/S/D to move (Q to quit): ");
        scanf(" %c", &command);

        if (command == 'q' || command == 'Q') {
            break;
        } else if (command == 'w' || command == 'W') {
            move_player(0, -1);
        } else if (command == 's' || command == 'S') {
            move_player(0, 1);
        } else if (command == 'a' || command == 'A') {
            move_player(-1, 0);
        } else if (command == 'd' || command == 'D') {
            move_player(1, 0);
        } else {
            printf("Invalid command!\n");
        }
    }
    
    return 0;
}