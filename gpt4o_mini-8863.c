//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <ctype.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_TREASURES 5
#define NUM_MONSTERS 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int is_alive;
} Monster;

typedef struct {
    Position position;
    int treasures_collected;
} Player;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Monster monsters[NUM_MONSTERS];

void generate_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '.';
        }
    }

    // Place treasures
    for (int i = 0; i < NUM_TREASURES; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        while (map[y][x] != '.') {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        }
        map[y][x] = 'T'; // Treasure
    }

    // Place monsters
    for (int i = 0; i < NUM_MONSTERS; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        while (map[y][x] != '.') {
            x = rand() % MAP_WIDTH;
            y = rand() % MAP_HEIGHT;
        }
        monsters[i].position.x = x;
        monsters[i].position.y = y;
        monsters[i].is_alive = 1;
        map[y][x] = 'M'; // Monster
    }
}

void draw_map() {
    system("clear"); // Clear screen for Linux
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (player.position.x == x && player.position.y == y) {
                printf("P "); // Player representation
            } else {
                printf("%c ", map[y][x]); // Map representation
            }
        }
        printf("\n");
    }
}

void move_player(char direction) {
    int new_x = player.position.x;
    int new_y = player.position.y;

    switch (tolower(direction)) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
    }

    // Check bounds
    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        player.position.x = new_x;
        player.position.y = new_y;

        // Check for treasure
        if (map[new_y][new_x] == 'T') {
            player.treasures_collected++;
            map[new_y][new_x] = '.'; // Remove treasure
            printf("You collected a treasure! Total: %d\n", player.treasures_collected);
        }
    } else {
        printf("Can't move out of bounds!\n");
    }
}

void check_monster_encounters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        if (monsters[i].is_alive && monsters[i].position.x == player.position.x && monsters[i].position.y == player.position.y) {
            printf("A monster has encountered you! You must retreat!\n");
            player.position.x = (player.position.x > 0) ? player.position.x - 1 : player.position.x;
            player.position.y = (player.position.y > 0) ? player.position.y - 1 : player.position.y;
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    player.position.x = 0;
    player.position.y = 0;
    player.treasures_collected = 0;

    generate_map();

    char command;
    while (1) {
        draw_map();
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);

        if (command == 'q') {
            printf("Exiting the game. Thanks for playing!\n");
            break;
        }

        move_player(command);
        check_monster_encounters();
    }

    return 0;
}