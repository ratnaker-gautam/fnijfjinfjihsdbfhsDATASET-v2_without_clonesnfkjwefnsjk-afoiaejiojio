//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define PLAYER_SYMBOL '@'
#define EMPTY_SYMBOL '.'
#define WALL_SYMBOL '#'

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position top_left;
    Position bottom_right;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Room rooms[MAX_ROOMS];
int room_count = 0;
Position player_pos;

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = WALL_SYMBOL;
        }
    }
}

void create_room(Room room) {
    for (int y = room.top_left.y; y <= room.bottom_right.y; y++) {
        for (int x = room.top_left.x; x <= room.bottom_right.x; x++) {
            map[y][x] = EMPTY_SYMBOL;
        }
    }
}

int generate_room() {
    int w = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int h = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int x = rand() % (MAP_WIDTH - w - 1) + 1;
    int y = rand() % (MAP_HEIGHT - h - 1) + 1;

    Room new_room = {{x, y}, {x + w - 1, y + h - 1}};

    for (int i = 0; i < room_count; i++) {
        Room existing_room = rooms[i];
        if (!(new_room.top_left.x > existing_room.bottom_right.x || 
              new_room.bottom_right.x < existing_room.top_left.x || 
              new_room.top_left.y > existing_room.bottom_right.y || 
              new_room.bottom_right.y < existing_room.top_left.y)) {
            return 0; // Room overlaps
        }
    }

    rooms[room_count++] = new_room;
    create_room(new_room);
    return 1;
}

void generate_rooms() {
    while (room_count < MAX_ROOMS) {
        if (generate_room()) {
            // Room created successfully
        }
    }
}

void place_player() {
    player_pos.x = 1;
    player_pos.y = 1;
    map[player_pos.y][player_pos.x] = PLAYER_SYMBOL;
}

void render() {
    system("clear");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player_pos.x + dx;
    int new_y = player_pos.y + dy;

    if (new_x > 0 && new_x < MAP_WIDTH - 1 && new_y > 0 && new_y < MAP_HEIGHT - 1) {
        if (map[new_y][new_x] == EMPTY_SYMBOL) {
            map[player_pos.y][player_pos.x] = EMPTY_SYMBOL; // Clear old position
            player_pos.x = new_x;
            player_pos.y = new_y;
            map[player_pos.y][player_pos.x] = PLAYER_SYMBOL; // Set new position
        }
    }
}

void handle_input() {
    char input;
    read(STDIN_FILENO, &input, 1);
    switch (input) {
        case 'w': move_player(0, -1); break; // Up
        case 's': move_player(0, 1); break; // Down
        case 'a': move_player(-1, 0); break; // Left
        case 'd': move_player(1, 0); break; // Right
        case 'q': exit(0); // Quit
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    generate_rooms();
    place_player();

    while (1) {
        render();
        handle_input();
    }

    return 0;
}