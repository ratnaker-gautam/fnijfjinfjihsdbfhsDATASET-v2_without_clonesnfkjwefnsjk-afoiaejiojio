//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 10
#define MAX_ROOM 10
#define HERO 'H'
#define DOOR 'D'
#define WALL '#'
#define POTION 'P'
#define MONSTER 'M'
#define STAIRS 'S'
#define EMPTY '.'

typedef struct {
    int x, y;
} position;

position random_position() {
    position pos;
    pos.x = rand() % WIDTH;
    pos.y = rand() % HEIGHT;
    return pos;
}

void generate_map(char map[HEIGHT][WIDTH]) {
    int i, j, rooms = 0;
    position room_pos;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j] = WALL;
        }
    }

    while (rooms < MAX_ROOM) {
        room_pos = random_position();
        if (map[room_pos.y][room_pos.x] == WALL) {
            map[room_pos.y][room_pos.x] = EMPTY;
            int room_width = rand() % 5 + 5;
            int room_height = rand() % 5 + 5;
            for (i = room_pos.y; i < room_pos.y + room_height; i++) {
                for (j = room_pos.x; j < room_pos.x + room_width; j++) {
                    map[i][j] = EMPTY;
                }
            }
            rooms++;
        }
    }

    map[0][0] = STAIRS;
    map[HEIGHT - 1][WIDTH - 1] = STAIRS;
}

void print_map(char map[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
}

void main() {
    srand(time(NULL));
    char map[HEIGHT][WIDTH];
    generate_map(map);
    print_map(map);

    int hero_x = 1, hero_y = 1;
    while (map[hero_y][hero_x] != STAIRS) {
        position new_pos;
        switch (rand() % 4) {
            case 0:
                new_pos.x--;
                break;
            case 1:
                new_pos.x++;
                break;
            case 2:
                new_pos.y--;
                break;
            case 3:
                new_pos.y++;
                break;
        }

        if (map[new_pos.y][new_pos.x] != WALL) {
            hero_x = new_pos.x;
            hero_y = new_pos.y;
        }
    }

    printf("You have reached the end of the dungeon.\n");
}