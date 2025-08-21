//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MAX_SIZE 3
#define ROOM_MIN_SIZE 2
#define PLAYER_SYMBOL '@'
#define ENEMY_SYMBOL 'E'
#define EMPTY_SYMBOL '.'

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
} Enemy;

typedef struct {
    Point position;
    int width, height;
} Room;

char map[MAP_WIDTH][MAP_HEIGHT];
Player player;
Enemy enemies[MAX_ROOMS];
int enemy_count = 0;

void init_map() {
    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            map[x][y] = EMPTY_SYMBOL;
        }
    }
}

void place_player() {
    player.position.x = MAP_WIDTH / 2;
    player.position.y = MAP_HEIGHT / 2;
    map[player.position.x][player.position.y] = PLAYER_SYMBOL;
}

void create_room(Room room) {
    for (int x = room.position.x; x < room.position.x + room.width; x++) {
        for (int y = room.position.y; y < room.position.y + room.height; y++) {
            map[x][y] = EMPTY_SYMBOL;
        }
    }
}

Room generate_room() {
    Room room;
    room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.position.x = rand() % (MAP_WIDTH - room.width);
    room.position.y = rand() % (MAP_HEIGHT - room.height);
    return room;
}

void add_enemy() {
    if (enemy_count < MAX_ROOMS) {
        enemies[enemy_count].position.x = rand() % MAP_WIDTH;
        enemies[enemy_count].position.y = rand() % MAP_HEIGHT;
        enemies[enemy_count].health = 3; // each enemy starts with 3 health
        enemy_count++;
    }
}

void generate_dungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room room = generate_room();
        create_room(room);
        add_enemy();
    }
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[x][y]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player.position.x + dx;
    int new_y = player.position.y + dy;
    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        if (map[new_x][new_y] == EMPTY_SYMBOL || map[new_x][new_y] == ENEMY_SYMBOL) {
            map[player.position.x][player.position.y] = EMPTY_SYMBOL; // Clear old position
            player.position.x = new_x;
            player.position.y = new_y;
            map[player.position.x][player.position.y] = PLAYER_SYMBOL; // Set new position
        }
    }
}

void enemy_turn() {
    for (int i = 0; i < enemy_count; i++) {
        if (player.position.x == enemies[i].position.x && player.position.y == enemies[i].position.y) {
            printf("An enemy has found you!\n");
            player.health -= 1; // Simplified damage
            printf("Player health: %d\n", player.health);
        }
    }
}

int main() {
    srand(time(NULL));
    init_map();
    place_player();
    generate_dungeon();
    print_map();

    char command;
    while (player.health > 0) {
        printf("Move (w/a/s/d): ");
        scanf(" %c", &command);
        switch (command) {
            case 'w': move_player(0, -1); break;
            case 'a': move_player(-1, 0); break;
            case 's': move_player(0, 1); break;
            case 'd': move_player(1, 0); break;
            default: printf("Invalid command!\n"); break;
        }
        enemy_turn();
        print_map();
    }

    printf("Game Over!\n");
    return 0;
}