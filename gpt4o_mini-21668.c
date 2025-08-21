//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

char map[MAP_HEIGHT][MAP_WIDTH];
int playerX, playerY;

typedef struct {
    int x, y, width, height;
} Room;

Room rooms[NUM_ROOMS];

void init_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '#'; // Wall
        }
    }
}

int place_room(Room *room) {
    int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;

    int x = rand() % (MAP_WIDTH - width - 1) + 1;
    int y = rand() % (MAP_HEIGHT - height - 1) + 1;

    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            if (map[i][j] != '#') {
                return 0; // Room overlaps
            }
        }
    }

    room->x = x;
    room->y = y;
    room->width = width;
    room->height = height;

    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            map[i][j] = '.'; // Floor
        }
    }

    return 1;
}

void create_rooms() {
    for (int i = 0; i < NUM_ROOMS; ) {
        Room room;
        if (place_room(&room)) {
            rooms[i] = room;
            i++;
        }
    }
}

void spawn_player() {
    playerX = rooms[0].x + rooms[0].width / 2;
    playerY = rooms[0].y + rooms[0].height / 2;
    map[playerY][playerX] = '@'; // Player symbol
}

void display_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int move_player(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (newX > 0 && newX < MAP_WIDTH - 1 && newY > 0 && newY < MAP_HEIGHT - 1) {
        if (map[newY][newX] == '.') { // Move into a floor tile
            map[playerY][playerX] = '.';
            playerX = newX;
            playerY = newY;
            map[playerY][playerX] = '@';
            return 1;
        } else if (map[newY][newX] == '#') {
            return 0; // Hit a wall
        }
    }
    return 0; // Invalid move
}

int main() {
    srand(time(NULL));
    init_map();
    create_rooms();
    spawn_player();
    
    char command;
    while (1) {
        display_map();
        printf("Move (w/a/s/d), or 'q' to quit: ");
        command = getchar();
        getchar(); // Consume newline

        switch (command) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break; // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break; // Right
            case 'q': exit(0);
            default: break;
        }
    }

    return 0;
}