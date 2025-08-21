//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ENEMIES 5
#define MAX_ITEMS 3

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x = 1, player_y = 1;
int enemy_x[MAX_ENEMIES], enemy_y[MAX_ENEMIES];
int item_x[MAX_ITEMS], item_y[MAX_ITEMS];

void init_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (y == 0 || y == MAP_HEIGHT - 1 || x == 0 || x == MAP_WIDTH - 1) {
                map[y][x] = '#'; // wall
            } else {
                map[y][x] = '.'; // empty space
            }
        }
    }
}

void place_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemy_x[i] = rand() % (MAP_WIDTH - 2) + 1;
        enemy_y[i] = rand() % (MAP_HEIGHT - 2) + 1;
        if (map[enemy_y[i]][enemy_x[i]] == '.') {
            map[enemy_y[i]][enemy_x[i]] = 'E'; // enemy
        }
    }
}

void place_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        item_x[i] = rand() % (MAP_WIDTH - 2) + 1;
        item_y[i] = rand() % (MAP_HEIGHT - 2) + 1;
        if (map[item_y[i]][item_x[i]] == '.') {
            map[item_y[i]][item_x[i]] = 'I'; // item
        }
    }
}

void print_map() {
    system("clear");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (y == player_y && x == player_x) {
                printf("@"); // player
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

void move_player(char direction) {
    int new_x = player_x, new_y = player_y;
    switch (direction) {
        case 'w': new_y--; break; // up
        case 's': new_y++; break; // down
        case 'a': new_x--; break; // left
        case 'd': new_x++; break; // right
    }
    
    if (new_x < 1 || new_x >= MAP_WIDTH - 1 || new_y < 1 || new_y >= MAP_HEIGHT - 1) {
        return; // out of bounds
    }

    if (map[new_y][new_x] == '#' || (map[new_y][new_x] == 'E')) {
        return; // collision with wall or enemy
    }

    player_x = new_x;
    player_y = new_y;

    // Check for item collection
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (item_x[i] == player_x && item_y[i] == player_y) {
            printf("You found an item!\n");
            map[player_y][player_x] = '.'; // remove item
            item_x[i] = item_y[i] = -1; // set to invalid
        }
    }
}

void player_action() {
    char action;
    printf("Move (w/a/s/d): ");
    scanf(" %c", &action);
    move_player(action);
}

int main() {
    srand(time(NULL));
    init_map();
    place_enemies();
    place_items();

    while (1) {
        print_map();
        player_action();
    }

    return 0;
}