//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define EMPTY '.'
#define WALL '#'
#define PLAYER '@'
#define ENEMY 'E'

typedef struct {
    int x, y;
} Position;

typedef struct {
    int x1, y1, x2, y2;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Position player;
Room rooms[MAX_ROOMS];
int num_rooms = 0;

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = WALL; // Fill with walls
        }
    }
}

void create_room(Room room) {
    for (int y = room.y1; y <= room.y2; y++) {
        for (int x = room.x1; x <= room.x2; x++) {
            map[y][x] = EMPTY; // Empty space
        }
    }
}

int does_room_intersect(Room room) {
    for (int i = 0; i < num_rooms; i++) {
        if (!(room.x2 < rooms[i].x1 || room.x1 > rooms[i].x2 || 
              room.y2 < rooms[i].y1 || room.y1 > rooms[i].y2)) {
            return 1; // Intersection detected
        }
    }
    return 0;
}

Room generate_room() {
    Room room;
    int width = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
    int height = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
    
    room.x1 = (rand() % (MAP_WIDTH - width - 1)) + 1;
    room.y1 = (rand() % (MAP_HEIGHT - height - 1)) + 1;
    room.x2 = room.x1 + width - 1;
    room.y2 = room.y1 + height - 1;
    
    return room;
}

void place_player() {
    player.x = rooms[0].x1 + 1;
    player.y = rooms[0].y1 + 1;
    map[player.y][player.x] = PLAYER;
}

void generate_dungeon() {
    while (num_rooms < MAX_ROOMS) {
        Room room = generate_room();
        if (!does_room_intersect(room)) {
            create_room(room);
            rooms[num_rooms] = room;
            num_rooms++;
        }
    }
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;
    if (map[new_y][new_x] == EMPTY || map[new_y][new_x] == ENEMY) {
        map[player.y][player.x] = EMPTY; // Clear old position
        player.x = new_x;
        player.y = new_y;
        map[player.y][player.x] = PLAYER; // Place player in new position
    }
}

void spawn_enemies() {
    for (int i = 1; i < num_rooms; i++) {
        int enemy_x = (rand() % (rooms[i].x2 - rooms[i].x1 - 1)) + rooms[i].x1 + 1;
        int enemy_y = (rand() % (rooms[i].y2 - rooms[i].y1 - 1)) + rooms[i].y1 + 1;
        if (map[enemy_y][enemy_x] == EMPTY) { // Check if position is empty
            map[enemy_y][enemy_x] = ENEMY;
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    generate_dungeon();
    place_player();
    spawn_enemies();
    
    char command;
    while (1) {
        print_map();
        printf("Enter command (wasd to move, q to quit): ");
        command = getchar();
        getchar(); // Consume newline
        
        if (command == 'q') break;

        switch (command) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break;  // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break;  // Right
        }
    }

    return 0;
}