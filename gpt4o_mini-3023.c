//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_MONSTERS 5
#define EMPTY '.'
#define WALL '#'
#define PLAYER '@'
#define MONSTER 'M'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
} Entity;

char map[MAP_HEIGHT][MAP_WIDTH];
Entity player;
Entity monsters[MAX_MONSTERS];

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) {
                map[y][x] = WALL;
            } else {
                map[y][x] = EMPTY;
            }
        }
    }
}

void place_player() {
    player.pos.x = MAP_WIDTH / 2;
    player.pos.y = MAP_HEIGHT / 2;
    map[player.pos.y][player.pos.x] = PLAYER;
}

void place_monsters() {
    srand(time(0));
    for (int i = 0; i < MAX_MONSTERS; i++) {
        while (1) {
            int x = rand() % (MAP_WIDTH - 2) + 1;
            int y = rand() % (MAP_HEIGHT - 2) + 1;
            if (map[y][x] == EMPTY) {
                monsters[i].pos.x = x;
                monsters[i].pos.y = y;
                monsters[i].symbol = MONSTER;
                map[y][x] = MONSTER;
                break;
            }
        }
    }
}

void display_map() {
    system("clear"); // Use "cls" for Windows users
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;
    if (map[new_y][new_x] == EMPTY) {
        map[player.pos.y][player.pos.x] = EMPTY; // Clear old position
        player.pos.x = new_x;
        player.pos.y = new_y;
        map[new_y][new_x] = PLAYER; // Set new position
    }
}

void move_monsters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        if (monsters[i].pos.x != -1) {
            // Simple random movement for monsters
            int direction = rand() % 4;
            int dx = 0, dy = 0;
            if (direction == 0) dy = -1; // Up
            if (direction == 1) dy = 1;  // Down
            if (direction == 2) dx = -1; // Left
            if (direction == 3) dx = 1;  // Right

            int new_x = monsters[i].pos.x + dx;
            int new_y = monsters[i].pos.y + dy;
            if (map[new_y][new_x] == EMPTY) {
                map[monsters[i].pos.y][monsters[i].pos.x] = EMPTY; // Clear old position
                monsters[i].pos.x = new_x;
                monsters[i].pos.y = new_y;
                map[new_y][new_x] = MONSTER; // Set new position
            }
        }
    }
}

int main() {
    char command;
    initialize_map();
    place_player();
    place_monsters();

    while (1) {
        display_map();
        printf("Enter command (WASD to move): ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break;  // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break;  // Right
            default: continue;
        }
        move_monsters();
    }

    return 0;
}