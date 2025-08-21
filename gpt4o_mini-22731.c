//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 2
#define ROOM_MAX_SIZE 4

typedef struct {
    int x, y;
    int width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '#'; // Wall
        }
    }
}

bool is_space_available(int x, int y, int width, int height) {
    for (int j = y; j < y + height; j++) {
        for (int i = x; i < x + width; i++) {
            if (j >= MAP_HEIGHT || i >= MAP_WIDTH || map[j][i] != '#') {
                return false;
            }
        }
    }
    return true;
}

void place_room(int x, int y, int width, int height) {
    for (int j = y; j < y + height; j++) {
        for (int i = x; i < x + width; i++) {
            map[j][i] = '.'; // Floor
        }
    }
}

void generate_rooms() {
    srand(time(NULL));
    while (room_count < MAX_ROOMS) {
        int width = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        int height = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        int x = rand() % (MAP_WIDTH - width);
        int y = rand() % (MAP_HEIGHT - height);

        if (is_space_available(x, y, width, height)) {
            place_room(x, y, width, height);
            rooms[room_count++] = (Room){x, y, width, height};
        }
    }
}

void display_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    initialize_map();
    generate_rooms();
    display_map();
    
    int player_x = 1;
    int player_y = 1;
    map[player_y][player_x] = '@'; // Player symbol

    while (true) {
        display_map();
        char action;
        printf("Move (WASD): ");
        scanf(" %c", &action);

        map[player_y][player_x] = '.'; // Clear current position

        switch (action) {
            case 'w': player_y = (player_y > 0 && map[player_y - 1][player_x] != '#') ? player_y - 1 : player_y; break;
            case 's': player_y = (player_y < MAP_HEIGHT - 1 && map[player_y + 1][player_x] != '#') ? player_y + 1 : player_y; break;
            case 'a': player_x = (player_x > 0 && map[player_y][player_x - 1] != '#') ? player_x - 1 : player_x; break;
            case 'd': player_x = (player_x < MAP_WIDTH - 1 && map[player_y][player_x + 1] != '#') ? player_x + 1 : player_x; break;
            default: printf("Invalid move!\n"); break;
        }

        map[player_y][player_x] = '@'; // Update new position
    }

    return 0;
}