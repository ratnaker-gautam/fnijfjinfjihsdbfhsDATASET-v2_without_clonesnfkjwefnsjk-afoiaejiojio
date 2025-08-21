//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 15
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[HEIGHT][WIDTH];

void initialize_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '#'; // Walls
        }
    }
}

void create_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            dungeon[y][x] = '.'; // Empty space
        }
    }
}

int room_overlaps(Room room) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (room.y < HEIGHT && room.x < WIDTH && 
            room.y + room.height < HEIGHT && room.x + room.width < WIDTH) {
            for (int y = room.y; y < room.y + room.height; y++) {
                for (int x = room.x; x < room.x + room.width; x++) {
                    if (dungeon[y][x] == '.') {
                        return 1; // Overlapping with existing room
                    }
                }
            }
        }
    }
    return 0; // No overlap
}

void generate_dungeon() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room room;
        room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        room.x = rand() % (WIDTH - room.width - 1) + 1;
        room.y = rand() % (HEIGHT - room.height - 1) + 1;

        if (!room_overlaps(room)) {
            create_room(room);
        }
    }
}

void print_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void player_move(int *px, int *py, char direction) {
    int new_x = *px;
    int new_y = *py;

    switch (direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
        default: printf("Invalid move\n"); return;
    }

    if (new_x > 0 && new_x < WIDTH - 1 && new_y > 0 && new_y < HEIGHT - 1 && dungeon[new_y][new_x] == '.') {
        *px = new_x;
        *py = new_y;
    } else {
        printf("Can't move there!\n");
    }
}

int main() {
    int player_x = 1, player_y = 1;
    initialize_dungeon();
    generate_dungeon();
    dungeon[player_y][player_x] = '@'; // Player's starting position

    char input;
    while (1) {
        system("clear"); // Clear the console (Linux)
        print_dungeon();
        printf("Move (w/a/s/d): ");
        scanf(" %c", &input);
        dungeon[player_y][player_x] = '.'; // Clear player previous position
        player_move(&player_x, &player_y, input);
        dungeon[player_y][player_x] = '@'; // Update player new position
    }

    return 0;
}