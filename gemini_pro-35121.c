//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Map dimensions
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Tile types
#define TILE_EMPTY '.'
#define TILE_WALL '#'
#define TILE_PLAYER '@'
#define TILE_MONSTER 'M'

// Directions
#define DIR_UP 'w'
#define DIR_DOWN 's'
#define DIR_LEFT 'a'
#define DIR_RIGHT 'd'

// Structs
typedef struct {
    int x, y;
} Position;

typedef struct {
    char type;
    Position pos;
} Entity;

// Global variables
Entity player;
Entity monsters[100];
char map[MAP_HEIGHT][MAP_WIDTH];

// Function prototypes
void init_game();
void generate_map();
void place_entities();
void print_map();
void handle_input();
void move_player(char dir);
void move_monsters();
int check_collisions();

int main() {
    init_game();

    while (1) {
        print_map();
        handle_input();
        move_monsters();

        if (check_collisions()) {
            printf("Game over!\n");
            break;
        }
    }

    return 0;
}

void init_game() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize player
    player.type = TILE_PLAYER;
    player.pos.x = MAP_WIDTH / 2;
    player.pos.y = MAP_HEIGHT / 2;

    // Initialize monsters
    for (int i = 0; i < 100; i++) {
        monsters[i].type = TILE_MONSTER;
        monsters[i].pos.x = rand() % MAP_WIDTH;
        monsters[i].pos.y = rand() % MAP_HEIGHT;
    }

    // Generate map
    generate_map();

    // Place entities on the map
    place_entities();
}

void generate_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (rand() % 100 < 20) {
                map[y][x] = TILE_WALL;
            } else {
                map[y][x] = TILE_EMPTY;
            }
        }
    }
}

void place_entities() {
    map[player.pos.y][player.pos.x] = TILE_PLAYER;

    for (int i = 0; i < 100; i++) {
        map[monsters[i].pos.y][monsters[i].pos.x] = TILE_MONSTER;
    }
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void handle_input() {
    char dir = getchar();

    switch (dir) {
        case DIR_UP:
            move_player(DIR_UP);
            break;
        case DIR_DOWN:
            move_player(DIR_DOWN);
            break;
        case DIR_LEFT:
            move_player(DIR_LEFT);
            break;
        case DIR_RIGHT:
            move_player(DIR_RIGHT);
            break;
        default:
            break;
    }
}

void move_player(char dir) {
    int dx = 0, dy = 0;

    switch (dir) {
        case DIR_UP:
            dy = -1;
            break;
        case DIR_DOWN:
            dy = 1;
            break;
        case DIR_LEFT:
            dx = -1;
            break;
        case DIR_RIGHT:
            dx = 1;
            break;
    }

    if (map[player.pos.y + dy][player.pos.x + dx] == TILE_EMPTY) {
        map[player.pos.y][player.pos.x] = TILE_EMPTY;
        player.pos.x += dx;
        player.pos.y += dy;
        map[player.pos.y][player.pos.x] = TILE_PLAYER;
    }
}

void move_monsters() {
    for (int i = 0; i < 100; i++) {
        int dx = 0, dy = 0;

        if (monsters[i].pos.x > player.pos.x) {
            dx = -1;
        } else if (monsters[i].pos.x < player.pos.x) {
            dx = 1;
        }

        if (monsters[i].pos.y > player.pos.y) {
            dy = -1;
        } else if (monsters[i].pos.y < player.pos.y) {
            dy = 1;
        }

        if (map[monsters[i].pos.y + dy][monsters[i].pos.x + dx] == TILE_EMPTY) {
            map[monsters[i].pos.y][monsters[i].pos.x] = TILE_EMPTY;
            monsters[i].pos.x += dx;
            monsters[i].pos.y += dy;
            map[monsters[i].pos.y][monsters[i].pos.x] = TILE_MONSTER;
        }
    }
}

int check_collisions() {
    for (int i = 0; i < 100; i++) {
        if (player.pos.x == monsters[i].pos.x && player.pos.y == monsters[i].pos.y) {
            return 1;
        }
    }

    return 0;
}