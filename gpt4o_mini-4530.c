//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24
#define MAX_ROOMS 10
#define ROOM_WIDTH 8
#define ROOM_HEIGHT 6

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position top_left;
    Position bottom_right;
} Room;

char dungeon[MAX_HEIGHT][MAX_WIDTH];
Position player;

void init_dungeon() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            dungeon[y][x] = '#'; // Wall
        }
    }
}

void generate_room(Room room) {
    for (int y = room.top_left.y; y < room.bottom_right.y; y++) {
        for (int x = room.top_left.x; x < room.bottom_right.x; x++) {
            dungeon[y][x] = '.'; // Floor
        }
    }
}

int check_room_overlap(Room room, Room rooms[], int room_count) {
    for (int i = 0; i < room_count; i++) {
        if (!(room.bottom_right.x <= rooms[i].top_left.x || 
              room.top_left.x >= rooms[i].bottom_right.x ||
              room.bottom_right.y <= rooms[i].top_left.y || 
              room.top_left.y >= rooms[i].bottom_right.y)) {
            return 1; // Overlap found
        }
    }
    return 0; // No overlap
}

void create_rooms(Room rooms[], int *room_count) {
    srand(time(NULL));
    while (*room_count < MAX_ROOMS) {
        Room new_room;
        new_room.top_left.x = rand() % (MAX_WIDTH - ROOM_WIDTH - 1) + 1;
        new_room.top_left.y = rand() % (MAX_HEIGHT - ROOM_HEIGHT - 1) + 1;
        new_room.bottom_right.x = new_room.top_left.x + ROOM_WIDTH;
        new_room.bottom_right.y = new_room.top_left.y + ROOM_HEIGHT;

        if (!check_room_overlap(new_room, rooms, *room_count)) {
            rooms[*room_count] = new_room;
            generate_room(new_room);
            (*room_count)++;
        }
    }
}

void place_player() {
    player.x = 1 + rand() % (MAX_WIDTH - 2);
    player.y = 1 + rand() % (MAX_HEIGHT - 2);

    // Ensure the player is placed on a floor
    while (dungeon[player.y][player.x] != '.') {
        player.x = 1 + rand() % (MAX_WIDTH - 2);
        player.y = 1 + rand() % (MAX_HEIGHT - 2);
    }
}

void draw_dungeon() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("@"); // Player
            } else {
                printf("%c", dungeon[y][x]);
            }
        }
        printf("\n");
    }
}

void move_player(char input) {
    int new_x = player.x;
    int new_y = player.y;

    switch (input) {
        case 'w': new_y--; break;  // Up
        case 's': new_y++; break;  // Down
        case 'a': new_x--; break;  // Left
        case 'd': new_x++; break;  // Right
    }

    if (new_x >= 0 && new_x < MAX_WIDTH && new_y >= 0 && new_y < MAX_HEIGHT && dungeon[new_y][new_x] == '.') {
        player.x = new_x;
        player.y = new_y;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    int room_count = 0;

    init_dungeon();
    create_rooms(rooms, &room_count);
    place_player();

    char input;
    while (1) {
        system("clear"); // Clear the terminal screen (Linux/Mac)
        draw_dungeon();
        printf("Move (WASD): ");
        input = getchar();
        while (getchar() != '\n'); // Clear the input buffer
        move_player(input);
    }

    return 0;
}