//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ENEMIES 5
#define MAX_ITEMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int health;
    char symbol;
} Player;

typedef struct {
    Position pos;
    char symbol;
} Enemy;

typedef struct {
    Position pos;
    char symbol;
} Item;

char dungeon[MAP_HEIGHT][MAP_WIDTH];
Player player;
Enemy enemies[MAX_ENEMIES];
Item items[MAX_ITEMS];

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            dungeon[y][x] = '.';
        }
    }
}

void place_player() {
    player.pos.x = rand() % MAP_WIDTH;
    player.pos.y = rand() % MAP_HEIGHT;
    dungeon[player.pos.y][player.pos.x] = '@'; // Player symbol
}

void place_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].pos.x = rand() % MAP_WIDTH;
        enemies[i].pos.y = rand() % MAP_HEIGHT;
        enemies[i].symbol = 'E'; // Enemy symbol
        dungeon[enemies[i].pos.y][enemies[i].pos.x] = enemies[i].symbol;
    }
}

void place_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].pos.x = rand() % MAP_WIDTH;
        items[i].pos.y = rand() % MAP_HEIGHT;
        items[i].symbol = 'I'; // Item symbol
        dungeon[items[i].pos.y][items[i].pos.x] = items[i].symbol;
    }
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;

    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        dungeon[player.pos.y][player.pos.x] = '.';
        player.pos.x = new_x;
        player.pos.y = new_y;

        if (dungeon[player.pos.y][player.pos.x] == 'I') {
            printf("You found an item!\n");
        } else if (dungeon[player.pos.y][player.pos.x] == 'E') {
            printf("You encountered an enemy!\n");
        }

        dungeon[player.pos.y][player.pos.x] = '@';
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    place_player();
    place_enemies();
    place_items();

    char command;
    while (1) {
        print_map();
        printf("Move (w/a/s/d): ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break;  // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break;  // Right
            case 'q': return 0; // Quit
            default: printf("Invalid command!\n");
        }
    }

    return 0;
}