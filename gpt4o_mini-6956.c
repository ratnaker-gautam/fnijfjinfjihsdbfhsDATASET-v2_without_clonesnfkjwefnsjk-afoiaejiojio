//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Player player;

void initialize_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = '#'; // walls
        }
    }
}

bool place_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            if (dungeon[y][x] != '#') {
                return false; // overlap with existing room
            }
        }
    }
    // Place the room
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            dungeon[y][x] = '.'; // floor
        }
    }
    return true;
}

void generate_rooms() {
    srand(time(0));
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room room;
        room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        room.x = rand() % (DUNGEON_WIDTH - room.width - 1) + 1;
        room.y = rand() % (DUNGEON_HEIGHT - room.height - 1) + 1;

        if (place_room(room)) {
            // Optionally place the player in the first room only
            if (i == 0) {
                player.x = room.x + room.width / 2;
                player.y = room.y + room.height / 2;
            }
        }
    }
}

void display_dungeon() {
    system("clear"); // Clear the console
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("@"); // Player representation
            } else {
                printf("%c", dungeon[y][x]);
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;

    if (new_x > 0 && new_x < DUNGEON_WIDTH && new_y > 0 && new_y < DUNGEON_HEIGHT) {
        if (dungeon[new_y][new_x] == '.') { // Check for floor
            player.x = new_x;
            player.y = new_y;
        }
    }
}

int main() {
    player.x = 0;
    player.y = 0;
    initialize_dungeon();
    generate_rooms();
    char command;

    while (true) {
        display_dungeon();
        printf("Use WASD to move (W=Up, A=Left, S=Down, D=Right, Q=Quit): ");
        command = getchar();
        while (getchar() != '\n'); // Clear the input buffer

        switch (command) {
            case 'w': move_player(0, -1); break;
            case 's': move_player(0, 1); break;
            case 'a': move_player(-1, 0); break;
            case 'd': move_player(1, 0); break;
            case 'q': exit(0);
            default: break;
        }
    }

    return 0;
}