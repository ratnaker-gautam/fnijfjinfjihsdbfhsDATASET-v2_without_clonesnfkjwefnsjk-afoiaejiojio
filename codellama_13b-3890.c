//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ROOMS 10
#define MAX_ENEMIES 5
#define MAX_ITEMS 3
#define MAX_PLAYER_HEALTH 100

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    Coord coord;
    int health;
    int damage;
} Enemy;

typedef struct {
    Coord coord;
    int health;
} Item;

typedef struct {
    Coord coord;
    int health;
    int attack;
    int defense;
} Player;

typedef struct {
    Coord coord;
    int size;
} Room;

void init_enemies(Enemy enemies[], int num_enemies) {
    for (int i = 0; i < num_enemies; i++) {
        enemies[i].coord.x = rand() % MAX_ROOMS;
        enemies[i].coord.y = rand() % MAX_ROOMS;
        enemies[i].health = rand() % MAX_PLAYER_HEALTH;
        enemies[i].damage = rand() % 10;
    }
}

void init_items(Item items[], int num_items) {
    for (int i = 0; i < num_items; i++) {
        items[i].coord.x = rand() % MAX_ROOMS;
        items[i].coord.y = rand() % MAX_ROOMS;
        items[i].health = rand() % MAX_PLAYER_HEALTH;
    }
}

void init_player(Player *player) {
    player->coord.x = rand() % MAX_ROOMS;
    player->coord.y = rand() % MAX_ROOMS;
    player->health = MAX_PLAYER_HEALTH;
    player->attack = 5;
    player->defense = 5;
}

void init_rooms(Room rooms[], int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        rooms[i].coord.x = rand() % MAX_ROOMS;
        rooms[i].coord.y = rand() % MAX_ROOMS;
        rooms[i].size = rand() % 10 + 5;
    }
}

void print_map(Room rooms[], int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        printf("%d %d %d\n", rooms[i].coord.x, rooms[i].coord.y, rooms[i].size);
    }
}

void print_enemies(Enemy enemies[], int num_enemies) {
    for (int i = 0; i < num_enemies; i++) {
        printf("%d %d %d %d\n", enemies[i].coord.x, enemies[i].coord.y, enemies[i].health, enemies[i].damage);
    }
}

void print_items(Item items[], int num_items) {
    for (int i = 0; i < num_items; i++) {
        printf("%d %d %d\n", items[i].coord.x, items[i].coord.y, items[i].health);
    }
}

void print_player(Player *player) {
    printf("%d %d %d %d %d\n", player->coord.x, player->coord.y, player->health, player->attack, player->defense);
}

int main() {
    srand(time(NULL));

    int num_rooms = rand() % 10 + 5;
    int num_enemies = rand() % 5 + 1;
    int num_items = rand() % 3 + 1;

    Room rooms[num_rooms];
    Enemy enemies[num_enemies];
    Item items[num_items];
    Player player;

    init_rooms(rooms, num_rooms);
    init_enemies(enemies, num_enemies);
    init_items(items, num_items);
    init_player(&player);

    print_map(rooms, num_rooms);
    print_enemies(enemies, num_enemies);
    print_items(items, num_items);
    print_player(&player);

    return 0;
}