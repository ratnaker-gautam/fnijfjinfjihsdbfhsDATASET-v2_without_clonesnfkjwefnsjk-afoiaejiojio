//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define PLAYER_SYMBOL '@'
#define WALL_SYMBOL '#'
#define FLOOR_SYMBOL '.'

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x, player_y;

typedef struct {
    int x, y, width, height;
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = WALL_SYMBOL; // Fill the map with walls
        }
    }
}

void create_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            map[y][x] = FLOOR_SYMBOL; // Fill the room with floor
        }
    }
}

void connect_rooms(Room a, Room b) {
    int x1 = a.x + (a.width / 2);
    int y1 = a.y + (a.height / 2);
    int x2 = b.x + (b.width / 2);
    int y2 = b.y + (b.height / 2);

    // Randomly decide to create a horizontal or vertical corridor first
    if (rand() % 2) {
        // Horizontal corridor
        for (int x = x1; x <= x2; x++) {
            map[y1][x] = FLOOR_SYMBOL;
        }
        for (int y = y1; y <= y2; y++) {
            map[y][x2] = FLOOR_SYMBOL;
        }
    } else {
        // Vertical corridor
        for (int y = y1; y <= y2; y++) {
            map[y][x1] = FLOOR_SYMBOL;
        }
        for (int x = x1; x <= x2; x++) {
            map[y2][x] = FLOOR_SYMBOL;
        }
    }
}

void generate_rooms() {
    while (room_count < MAX_ROOMS) {
        int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int x = rand() % (MAP_WIDTH - width - 1) + 1;
        int y = rand() % (MAP_HEIGHT - height - 1) + 1;

        Room new_room = {x, y, width, height};
        
        int overlapping = 0;
        for (int i = 0; i < room_count; i++) {
            Room other_room = rooms[i];
            if (!(new_room.x + new_room.width < other_room.x ||
                  new_room.x > other_room.x + other_room.width ||
                  new_room.y + new_room.height < other_room.y ||
                  new_room.y > other_room.y + other_room.height)) {
                overlapping = 1;
                break;
            }
        }

        if (!overlapping) {
            create_room(new_room);
            if (room_count > 0) {
                connect_rooms(rooms[room_count - 1], new_room);
            }
            rooms[room_count++] = new_room;
        }
    }
}

void initialize_player() {
    player_x = 1;
    player_y = 1;
}

void display_map() {
    system("clear");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == player_x && y == player_y) {
                printf("%c", PLAYER_SYMBOL);
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (map[new_y][new_x] == FLOOR_SYMBOL) {
        player_x = new_x;
        player_y = new_y;
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    generate_rooms();
    initialize_player();

    char input;
    while (1) {
        display_map();
        printf("Move (WASD): ");
        scanf(" %c", &input);

        switch (input) {
            case 'w': move_player(0, -1); break;
            case 'a': move_player(-1, 0); break;
            case 's': move_player(0, 1); break;
            case 'd': move_player(1, 0); break;
            case 'q': return 0; // Quit
            default: printf("Invalid input!\n");
        }
    }

    return 0;
}