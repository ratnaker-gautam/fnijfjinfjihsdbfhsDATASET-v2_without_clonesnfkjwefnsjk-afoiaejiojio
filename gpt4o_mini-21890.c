//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MAX_SIZE 3
#define ROOM_MIN_SIZE 2

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int health;
} Player;

typedef struct {
    Point position;
    int health;
    char symbol;
} Enemy;

char map[MAP_WIDTH][MAP_HEIGHT];
Player player;
Enemy enemies[MAX_ROOMS];
int enemy_count = 0;

void initialize_map() {
    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            map[x][y] = '.';
        }
    }
}

void place_player() {
    player.position.x = MAP_WIDTH / 2;
    player.position.y = MAP_HEIGHT / 2;
    map[player.position.x][player.position.y] = '@';
}

void place_enemies() {
    srand(time(NULL));
    enemy_count = rand() % MAX_ROOMS + 1; // Somewhere between 1 and MAX_ROOMS
    for (int i = 0; i < enemy_count; i++) {
        enemies[i].health = 1;
        enemies[i].symbol = 'E';
        enemies[i].position.x = rand() % MAP_WIDTH;
        enemies[i].position.y = rand() % MAP_HEIGHT;
        while (map[enemies[i].position.x][enemies[i].position.y] != '.') {
            enemies[i].position.x = rand() % MAP_WIDTH;
            enemies[i].position.y = rand() % MAP_HEIGHT;
        }
        map[enemies[i].position.x][enemies[i].position.y] = enemies[i].symbol;
    }
}

void display_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[x][y]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int newX = player.position.x + dx;
    int newY = player.position.y + dy;
    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        if (map[newX][newY] == '.') {
            map[player.position.x][player.position.y] = '.';
            player.position.x = newX;
            player.position.y = newY;
            map[player.position.x][player.position.y] = '@';
        } else if (map[newX][newY] == 'E') {
            map[player.position.x][player.position.y] = '.';
            player.health -= 1;
            printf("You encountered an enemy! Health: %d\n", player.health);
            if (player.health <= 0) {
                printf("You have perished...\n");
                exit(0);
            }
            map[player.position.x][player.position.y] = '@';
        }
    }
}

int main() {
    initialize_map();
    player.health = 3; // Player starts with 3 health
    place_player();
    place_enemies();

    while (1) {
        display_map();
        printf("Move (w/a/s/d): ");
        char command;
        scanf(" %c", &command);
        if (command == 'w') move_player(-1, 0); // up
        else if (command == 's') move_player(1, 0); // down
        else if (command == 'a') move_player(0, -1); // left
        else if (command == 'd') move_player(0, 1); // right
        else printf("Invalid move!\n");
    }

    return 0;
}