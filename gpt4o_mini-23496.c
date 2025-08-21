//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'
#define ENEMY 'E'
#define TREASURE 'T'

typedef struct {
    int x;
    int y;
} Position;

char map[MAP_HEIGHT][MAP_WIDTH];

void initialize_map() {
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) ? WALL : EMPTY;
        }
    }
}

void place_player(Position *player) {
    player->x = 1 + rand() % (MAP_WIDTH - 2);
    player->y = 1 + rand() % (MAP_HEIGHT - 2);
    map[player->y][player->x] = PLAYER;
}

void place_enemies(int num_enemies) {
    for(int i = 0; i < num_enemies; i++) {
        int x, y;
        do {
            x = 1 + rand() % (MAP_WIDTH - 2);
            y = 1 + rand() % (MAP_HEIGHT - 2);
        } while(map[y][x] != EMPTY);
        map[y][x] = ENEMY;
    }
}

void place_treasure() {
    int x, y;
    do {
        x = 1 + rand() % (MAP_WIDTH - 2);
        y = 1 + rand() % (MAP_HEIGHT - 2);
    } while(map[y][x] != EMPTY);
    map[y][x] = TREASURE;
}

void display_map() {
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

bool move_player(Position *player, int dx, int dy) {
    int new_x = player->x + dx;
    int new_y = player->y + dy;

    if(map[new_y][new_x] == WALL) {
        return false;
    }
    if(map[new_y][new_x] == ENEMY) {
        printf("You encountered an enemy! Game Over!\n");
        return false;
    }
    if(map[new_y][new_x] == TREASURE) {
        printf("You've found the treasure! You win!\n");
        return false;
    }

    map[player->y][player->x] = EMPTY; // clear old position
    player->x = new_x;
    player->y = new_y;
    map[player->y][player->x] = PLAYER; // set new position
    return true;
}

int main() {
    srand(time(NULL));
    Position player;

    initialize_map();
    place_player(&player);
    place_enemies(5); // Place 5 enemies
    place_treasure();

    char command;
    while(true) {
        display_map();
        printf("Move your character (w: up, a: left, s: down, d: right, q: quit): ");
        scanf(" %c", &command);

        if(command == 'q') {
            printf("Goodbye!\n");
            break;
        }

        switch(command) {
            case 'w':
                if(!move_player(&player, 0, -1)) return 0;
                break;
            case 's':
                if(!move_player(&player, 0, 1)) return 0;
                break;
            case 'a':
                if(!move_player(&player, -1, 0)) return 0;
                break;
            case 'd':
                if(!move_player(&player, 1, 0)) return 0;
                break;
            default:
                printf("Invalid command!\n");
                break;
        }
    }

    return 0;
}