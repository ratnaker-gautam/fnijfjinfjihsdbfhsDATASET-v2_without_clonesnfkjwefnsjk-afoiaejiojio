//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5

typedef struct {
    int x, y, width, height;
} Room;

char map[HEIGHT][WIDTH];

void initialize_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = ' ';
        }
    }
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int overlap(Room a, Room b) {
    return !(a.x + a.width < b.x || b.x + b.width < a.x ||
             a.y + a.height < b.y || b.y + b.height < a.y);
}

void create_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            map[y][x] = '.';
        }
    }
}

void generate_rooms() {
    Room rooms[NUM_ROOMS];
    int room_count = 0;

    while (room_count < NUM_ROOMS) {
        Room new_room;
        new_room.width = rand() % 3 + 3;  // Room width between 3 to 5
        new_room.height = rand() % 3 + 3; // Room height between 3 to 5
        new_room.x = rand() % (WIDTH - new_room.width - 1) + 1;  // Random x starting point
        new_room.y = rand() % (HEIGHT - new_room.height - 1) + 1; // Random y starting point
        
        int collision = 0;
        for (int i = 0; i < room_count; i++) {
            if (overlap(new_room, rooms[i])) {
                collision = 1;
                break;
            }
        }

        if (!collision) {
            create_room(new_room);
            rooms[room_count++] = new_room;
        }
    }
}

void place_player() {
    int x, y;
    do {
        x = rand() % (WIDTH - 1) + 1;
        y = rand() % (HEIGHT - 1) + 1;
    } while (map[y][x] != ' ');

    map[y][x] = '@';
}

int main() {
    srand(time(NULL));
    initialize_map();
    generate_rooms();
    place_player();
    draw_map();
    
    printf("Welcome to the Rogue-like game! Find your way through the dungeons.\n");
    return 0;
}