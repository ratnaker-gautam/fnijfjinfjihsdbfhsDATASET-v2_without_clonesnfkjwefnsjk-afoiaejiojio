//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_TREASURES 5
#define NUM_MONSTERS 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Treasure;

typedef struct {
    int x, y;
} Monster;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Treasure treasures[NUM_TREASURES];
Monster monsters[NUM_MONSTERS];

void initialize_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '.';
        }
    }
}

void place_player() {
    player.x = rand() % MAP_WIDTH;
    player.y = rand() % MAP_HEIGHT;
    map[player.y][player.x] = 'P';
}

void place_treasures() {
    for (int i = 0; i < NUM_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x] != '.');
        treasures[i].x = x;
        treasures[i].y = y;
        map[y][x] = 'T';
    }
}

void place_monsters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        int x, y;
        do {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        } while (map[y][x] != '.');
        monsters[i].x = x;
        monsters[i].y = y;
        map[y][x] = 'M';
    }
}

void print_map() {
    system("clear"); // Use clear to refresh the console
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;
    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        if (map[new_y][new_x] == '.' || map[new_y][new_x] == 'T') {
            map[player.y][player.x] = '.';
            player.x = new_x;
            player.y = new_y;
            map[player.y][player.x] = 'P';
        } else if (map[new_y][new_x] == 'M') {
            printf("You encountered a monster! Game Over!\n");
            exit(0);
        }
    }
}

void collect_treasure() {
    for (int i = 0; i < NUM_TREASURES; i++) {
        if (player.x == treasures[i].x && player.y == treasures[i].y) {
            printf("You collected a treasure!\n");
            map[player.y][player.x] = '.';
            treasures[i].x = -1; // Mark as collected
            treasures[i].y = -1;
            break;
        }
    }
}

char get_input() {
    char c;
    printf("Move (WASD): ");
    scanf(" %c", &c);
    return c;
}

void game_loop() {
    while (1) {
        print_map();
        char input = get_input();
        switch (input) {
            case 'w': move_player(0, -1); break;
            case 's': move_player(0, 1); break;
            case 'a': move_player(-1, 0); break;
            case 'd': move_player(1, 0); break;
            default: 
                printf("Invalid input!\n");
                continue;
        }
        collect_treasure();
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    place_player();
    place_treasures();
    place_monsters();
    game_loop();
    return 0;
}