//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 7
#define PLAYER_SYMBOL '@'
#define ENEMY_SYMBOL '!'
#define EMPTY_SPACE '.'

typedef struct {
    int x, y;
} position;

typedef struct {
    position pos;
    char symbol;
} entity;

char dungeon[MAP_HEIGHT][MAP_WIDTH];
entity player;
entity enemies[MAX_ROOMS];
int enemy_count = 0;

void clear_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            dungeon[y][x] = EMPTY_SPACE;
        }
    }
}

void place_rooms() {
    int rooms_placed = 0;
    
    while(rooms_placed < MAX_ROOMS) {
        int w = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int h = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int x = rand() % (MAP_WIDTH - w - 1) + 1;
        int y = rand() % (MAP_HEIGHT - h - 1) + 1;

        int valid = 1;
        for (int j = 0; j < h && valid; j++) {
            for (int i = 0; i < w; i++) {
                if (dungeon[y + j][x + i] != EMPTY_SPACE) {
                    valid = 0;
                    break;
                }
            }
        }

        if (valid) {
            for (int j = 0; j < h; j++) {
                for (int i = 0; i < w; i++) {
                    dungeon[y + j][x + i] = EMPTY_SPACE;
                }
            }
            rooms_placed++;
        }
    }
}

void place_player() {
    player.pos.x = rand() % MAP_WIDTH;
    player.pos.y = rand() % MAP_HEIGHT;

    while (dungeon[player.pos.y][player.pos.x] != EMPTY_SPACE) {
        player.pos.x = rand() % MAP_WIDTH;
        player.pos.y = rand() % MAP_HEIGHT;
    }

    dungeon[player.pos.y][player.pos.x] = PLAYER_SYMBOL;
}

void place_enemies() {
    enemy_count = 0;

    while (enemy_count < MAX_ROOMS) {
        enemies[enemy_count].pos.x = rand() % MAP_WIDTH;
        enemies[enemy_count].pos.y = rand() % MAP_HEIGHT;

        if (dungeon[enemies[enemy_count].pos.y][enemies[enemy_count].pos.x] == EMPTY_SPACE) {
            enemies[enemy_count].symbol = ENEMY_SYMBOL;
            dungeon[enemies[enemy_count].pos.y][enemies[enemy_count].pos.x] = ENEMY_SYMBOL;
            enemy_count++;
        }
    }
}

void display_map() {
    printf("\nDungeon Layout:\n");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void move_player(char direction) {
    int new_x = player.pos.x;
    int new_y = player.pos.y;

    switch (direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
    }

    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        if (dungeon[new_y][new_x] == EMPTY_SPACE) {
            dungeon[player.pos.y][player.pos.x] = EMPTY_SPACE;
            player.pos.x = new_x;
            player.pos.y = new_y;
            dungeon[player.pos.y][player.pos.x] = PLAYER_SYMBOL;
        }
    }
}

int main() {
    srand(time(NULL));
    clear_map();
    place_rooms();
    place_player();
    place_enemies();
    display_map();

    char command;
    while(1) {
        printf("Move (w/a/s/d): ");
        scanf(" %c", &command);
        move_player(command);
        display_map();
    }
    
    return 0;
}