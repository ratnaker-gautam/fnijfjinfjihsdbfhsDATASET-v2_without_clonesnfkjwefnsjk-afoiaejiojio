//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[50];
    int health;
    int level;
    int x;
    int y;
    int items[5];
} Player;

typedef struct {
    char name[50];
    int x;
    int y;
} Enemy;

typedef struct {
    char name[50];
    int x;
    int y;
} Item;

Player create_player() {
    Player player;
    srand(time(NULL));
    sprintf(player.name, "Player %d", rand() % 100);
    player.health = rand() % 100 + 50;
    player.level = 1;
    player.x = rand() % 1000;
    player.y = rand() % 1000;
    for (int i = 0; i < 5; i++) {
        player.items[i] = rand() % 1000;
    }
    return player;
}

Enemy create_enemy() {
    Enemy enemy;
    srand(time(NULL));
    sprintf(enemy.name, "Enemy %d", rand() % 100);
    enemy.x = rand() % 1000;
    enemy.y = rand() % 1000;
    return enemy;
}

Item create_item() {
    Item item;
    srand(time(NULL));
    sprintf(item.name, "Item %d", rand() % 100);
    item.x = rand() % 1000;
    item.y = rand() % 1000;
    return item;
}

int main() {
    srand(time(NULL));
    Player player = create_player();
    Enemy enemy = create_enemy();
    Item item = create_item();

    printf("Welcome to the Rogue-like game!\n");
    printf("Your name is %s.\n", player.name);
    printf("You have %d health points.\n", player.health);
    printf("You are at position (%d, %d).\n", player.x, player.y);

    printf("An enemy appears!\n");
    printf("The enemy is named %s.\n", enemy.name);
    printf("The enemy is at position (%d, %d).\n", enemy.x, enemy.y);

    printf("You find an item!\n");
    printf("The item is named %s.\n", item.name);
    printf("The item is at position (%d, %d).\n", item.x, item.y);

    return 0;
}