//Falcon-180B DATASET v1.0 Category: Educational ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 10
#define MAX_PLAYERS 4

typedef struct {
    char name[20];
    int health;
    int attack;
    int defense;
} Player;

typedef struct {
    char name[20];
    int health;
    int attack;
    int defense;
} Enemy;

void generate_player(Player *player) {
    sprintf(player->name, "Player %d", rand() % MAX_PLAYERS + 1);
    player->health = rand() % 101;
    player->attack = rand() % 101;
    player->defense = rand() % 101;
}

void generate_enemy(Enemy *enemy) {
    sprintf(enemy->name, "Enemy %d", rand() % MAX_ENEMIES + 1);
    enemy->health = rand() % 101;
    enemy->attack = rand() % 101;
    enemy->defense = rand() % 101;
}

void display_player(Player player) {
    printf("Name: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Attack: %d\n", player.attack);
    printf("Defense: %d\n\n", player.defense);
}

void display_enemy(Enemy enemy) {
    printf("Name: %s\n", enemy.name);
    printf("Health: %d\n", enemy.health);
    printf("Attack: %d\n", enemy.attack);
    printf("Defense: %d\n\n", enemy.defense);
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    Enemy enemies[MAX_ENEMIES];

    for (int i = 0; i < MAX_PLAYERS; i++) {
        generate_player(&players[i]);
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        generate_enemy(&enemies[i]);
    }

    printf("Players:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        display_player(players[i]);
    }

    printf("Enemies:\n");
    for (int i = 0; i < MAX_ENEMIES; i++) {
        display_enemy(enemies[i]);
    }

    return 0;
}