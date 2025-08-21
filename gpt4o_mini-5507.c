//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y, width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Room rooms[MAX_ROOMS];

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++)
        for (int x = 0; x < MAP_WIDTH; x++)
            map[y][x] = '#';
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++)
            putchar(map[y][x]);
        putchar('\n');
    }
}

int can_place_room(int x, int y, int width, int height) {
    for (int i = y; i < y + height; i++)
        for (int j = x; j < x + width; j++)
            if (map[i][j] != '#')
                return 0;
    return 1;
}

void place_room(int x, int y, int width, int height) {
    for (int i = y; i < y + height; i++)
        for (int j = x; j < x + width; j++)
            map[i][j] = '.';
}

void generate_rooms() {
    srand(time(NULL));

    for (int r = 0; r < MAX_ROOMS; r++) {
        int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int x = rand() % (MAP_WIDTH - width - 1) + 1;
        int y = rand() % (MAP_HEIGHT - height - 1) + 1;

        if (can_place_room(x, y, width, height)) {
            place_room(x, y, width, height);
            rooms[r] = (Room){x, y, width, height};
        }
    }
}

int main() {
    printf("Welcome to the Dungeon!\n");
    initialize_map();
    generate_rooms();
    print_map();

    while (1) {
        char command;
        printf("Enter command (q to quit): ");
        command = getchar();
        getchar(); // consume newline

        if (command == 'q') {
            printf("Exiting the Dungeon.\n");
            break;
        } else {
            printf("Unknown command!\n");
        }
    }

    return 0;
}