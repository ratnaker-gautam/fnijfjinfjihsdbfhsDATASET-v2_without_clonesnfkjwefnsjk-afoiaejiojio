//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 5
#define MIN_ROOM_SIZE 3
#define MAX_ROOM_SIZE 6
#define EMPTY ' '
#define PLAYER '@'
#define MONSTER 'M'
#define TREASURE 'T'
#define WALL '#'

// Room structure
typedef struct {
    int x, y;
    int w, h;
} Room;

char map[HEIGHT][WIDTH];
Room rooms[MAX_ROOMS];

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to create a room on the map
void create_room(Room *room) {
    for (int y = room->y; y < room->y + room->h; y++) {
        for (int x = room->x; x < room->x + room->w; x++) {
            map[y][x] = EMPTY;
        }
    }
}

// Function to place walls around the room
void create_walls(Room *room) {
    for (int y = room->y - 1; y <= room->y + room->h; y++) {
        for (int x = room->x - 1; x <= room->x + room->w; x++) {
            if (x == room->x - 1 || x == room->x + room->w || y == room->y - 1 || y == room->y + room->h) {
                map[y][x] = WALL;
            }
        }
    }
}

// Function to place a player in the first room
void place_player(char *player_pos) {
    player_pos[0] = rooms[0].x + rand_range(1, rooms[0].w - 2);
    player_pos[1] = rooms[0].y + rand_range(1, rooms[0].h - 2);
    map[player_pos[1]][player_pos[0]] = PLAYER;
}

// Function to generate map with rooms
void generate_map() {
    int room_count = 0;

    while (room_count < MAX_ROOMS) {
        Room new_room;

        new_room.w = rand_range(MIN_ROOM_SIZE, MAX_ROOM_SIZE);
        new_room.h = rand_range(MIN_ROOM_SIZE, MAX_ROOM_SIZE);
        new_room.x = rand_range(1, WIDTH - new_room.w - 1);
        new_room.y = rand_range(1, HEIGHT - new_room.h - 1);

        // Check for overlap with existing rooms
        int overlap = 0;
        for (int i = 0; i < room_count; i++) {
            if (new_room.x < rooms[i].x + rooms[i].w && 
                new_room.x + new_room.w > rooms[i].x && 
                new_room.y < rooms[i].y + rooms[i].h && 
                new_room.y + new_room.h > rooms[i].y) {
                overlap = 1;
                break;
            }
        }

        if (!overlap) {
            rooms[room_count] = new_room;
            create_room(&rooms[room_count]);
            create_walls(&rooms[room_count]);
            room_count++;
        }
    }
}

// Function to display the map
void display_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

// Function to place monsters randomly in rooms
void place_monsters() {
    for (int i = 1; i < MAX_ROOMS; i++) {
        if (rand_range(0, 1) && (rooms[i].w > 2 && rooms[i].h > 2)) {
            int x = rand_range(rooms[i].x + 1, rooms[i].x + rooms[i].w - 2);
            int y = rand_range(rooms[i].y + 1, rooms[i].y + rooms[i].h - 2);
            map[y][x] = MONSTER;
        }
    }
}

// Function to place treasures in random rooms
void place_treasures() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rand_range(0, 1) && (rooms[i].w > 2 && rooms[i].h > 2)) {
            int x = rand_range(rooms[i].x + 1, rooms[i].x + rooms[i].w - 2);
            int y = rand_range(rooms[i].y + 1, rooms[i].y + rooms[i].h - 2);
            map[y][x] = TREASURE;
        }
    }
}

int main() {
    srand(time(NULL));
    char player_pos[2];

    // Initialize the map with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = WALL;
        }
    }

    generate_map();
    place_player(player_pos);
    place_monsters();
    place_treasures();

    display_map();

    printf("Player is positioned at (%d, %d)\n", player_pos[0], player_pos[1]);

    return 0;
}