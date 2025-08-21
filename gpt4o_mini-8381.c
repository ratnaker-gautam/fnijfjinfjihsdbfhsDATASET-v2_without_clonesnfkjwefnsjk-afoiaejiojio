//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y;
} Position;

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Position player;
Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = '#'; // Wall
        }
    }
}

int can_place_room(int room_x, int room_y, int width, int height) {
    for (int y = room_y; y < room_y + height; y++) {
        for (int x = room_x; x < room_x + width; x++) {
            if (x < 0 || y < 0 || x >= DUNGEON_WIDTH || y >= DUNGEON_HEIGHT || dungeon[y][x] != '#') {
                return 0; // Out of bounds or already occupied
            }
        }
    }
    return 1; // Can place the room
}

void place_room(int room_x, int room_y, int width, int height) {
    for (int y = room_y; y < room_y + height; y++) {
        for (int x = room_x; x < room_x + width; x++) {
            dungeon[y][x] = '.'; // Floor
        }
    }
}

void generate_rooms() {
    srand(time(NULL));
    while (room_count < MAX_ROOMS) {
        int width = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        int height = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1);
        int room_x = rand() % (DUNGEON_WIDTH - width);
        int room_y = rand() % (DUNGEON_HEIGHT - height);

        if (can_place_room(room_x, room_y, width, height)) {
            place_room(room_x, room_y, width, height);
            rooms[room_count++] = (Room){room_x, room_y, width, height}; // Store room details
        }
    }
}

void display_dungeon() {
    printf("\nDungeon Layout:\n");
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("@"); // Player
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

    if (new_x >= 0 && new_x < DUNGEON_WIDTH && new_y >= 0 && new_y < DUNGEON_HEIGHT && dungeon[new_y][new_x] == '.') {
        player.x = new_x;
        player.y = new_y;
    }
}

int main() {
    initialize_dungeon();
    generate_rooms();
    
    player.x = 1; // Starting position
    player.y = 1; // Ensure the starting position is valid

    char command;
    do {
        display_dungeon();
        printf("Move (WASD) or Quit (Q): ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': move_player(0, -1); break;
            case 'a': move_player(-1, 0); break;
            case 's': move_player(0, 1); break;
            case 'd': move_player(1, 0); break;
            case 'q': break;
            default: printf("Invalid command!\n"); break;
        }
    } while (command != 'q');

    printf("Thanks for playing!\n");
    return 0;
}