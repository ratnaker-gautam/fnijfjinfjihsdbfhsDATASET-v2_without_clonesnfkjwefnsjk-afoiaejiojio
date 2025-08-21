//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define EMPTY '.'
#define WALL '#'
#define PLAYER '@'

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[MAX_ROOMS];

void initialize_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = EMPTY;
        }
    }
}

void create_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            dungeon[y][x] = EMPTY;  // Keep the inside empty
        }
    }
    for (int y = room.y; y <= room.y + room.height; y++) {
        dungeon[y][room.x] = WALL;  // Left wall
        dungeon[y][room.x + room.width - 1] = WALL;  // Right wall
    }
    for (int x = room.x; x <= room.x + room.width; x++) {
        dungeon[room.y][x] = WALL;  // Top wall
        dungeon[room.y + room.height - 1][x] = WALL;  // Bottom wall
    }
}

int place_room(int index) {
    int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int x = rand() % (DUNGEON_WIDTH - width - 1) + 1;
    int y = rand() % (DUNGEON_HEIGHT - height - 1) + 1;

    Room new_room = { x, y, width, height };
    for (int i = 0; i < index; i++) {
        if (new_room.x < rooms[i].x + rooms[i].width &&
            new_room.x + new_room.width > rooms[i].x &&
            new_room.y < rooms[i].y + rooms[i].height &&
            new_room.y + new_room.height > rooms[i].y) {
            return 0; // Collision detected, can't place
        }
    }
  
    rooms[index] = new_room;
    create_room(new_room);
    return 1; // Room placed successfully
}

void generate_dungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        while (!place_room(i)) {
            // Keep trying until a room can be placed
        }
    }
}

void print_dungeon(int player_x, int player_y) {
    system("clear");
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            if (x == player_x && y == player_y) {
                printf("%c", PLAYER);
            } else {
                printf("%c", dungeon[y][x]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int player_x = DUNGEON_WIDTH / 2;
    int player_y = DUNGEON_HEIGHT / 2;

    initialize_dungeon();
    generate_dungeon();

    char input;
    while (1) {
        print_dungeon(player_x, player_y);
        printf("Move (WASD): ");
        input = getchar();
        getchar(); // Consume newline

        switch (input) {
            case 'w': if (player_y > 0) player_y--; break;
            case 's': if (player_y < DUNGEON_HEIGHT - 1) player_y++; break;
            case 'a': if (player_x > 0) player_x--; break;
            case 'd': if (player_x < DUNGEON_WIDTH - 1) player_x++; break;
            default: break;
        }

        if (dungeon[player_y][player_x] == WALL) {
            player_x = DUNGEON_WIDTH / 2;
            player_y = DUNGEON_HEIGHT / 2; // Reset on wall
        }
    }
  
    return 0;
}