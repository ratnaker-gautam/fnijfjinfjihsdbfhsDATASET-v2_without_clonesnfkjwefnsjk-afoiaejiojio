//GPT-4o-mini DATASET v1.0 Category: Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENEMIES 5
#define MAX_INVENTORY 3
#define MAX_NAME_LENGTH 20
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
} Enemy;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
    int inventory[MAX_INVENTORY];
    int num_items;
} Player;

void initializeEnemy(Enemy *enemy, const char *name, int health, int attack) {
    strcpy(enemy->name, name);
    enemy->health = health;
    enemy->attack = attack;
}

void initializePlayer(Player *player, const char *name, int health, int attack) {
    strcpy(player->name, name);
    player->health = health;
    player->attack = attack;
    player->num_items = 0;
}

void printPlayerStatus(Player *player) {
    printf("\nPlayer Status:\n");
    printf("Name: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Attack: %d\n", player->attack);
    printf("Items in inventory: %d\n", player->num_items);
}

void printEnemyStatus(Enemy *enemy) {
    printf("\nEnemy Status:\n");
    printf("Name: %s\n", enemy->name);
    printf("Health: %d\n", enemy->health);
    printf("Attack: %d\n", enemy->attack);
}

void battle(Player *player, Enemy *enemy) {
    printf("\nA wild %s appears!\n", enemy->name);
    while (player->health > 0 && enemy->health > 0) {
        enemy->health -= player->attack;
        printf("%s attacks %s for %d damage!\n", player->name, enemy->name, player->attack);
        if (enemy->health <= 0) {
            printf("%s defeated the %s!\n", player->name, enemy->name);
            return;
        }
        player->health -= enemy->attack;
        printf("%s attacks %s for %d damage!\n", enemy->name, player->name, enemy->attack);
        if (player->health <= 0) {
            printf("%s has been defeated!\n", player->name);
            return;
        }
    }
}

void collectItem(Player *player) {
    if (player->num_items < MAX_INVENTORY) {
        player->inventory[player->num_items] = rand() % 100 + 1; // Random item (1 to 100)
        printf("%s collected an item worth %d!\n", player->name, player->inventory[player->num_items]);
        player->num_items++;
    } else {
        printf("Inventory is full! Can't collect more items.\n");
    }
}

int main() {
    srand(time(NULL));
    Player player;
    Enemy enemies[MAX_ENEMIES];

    initializePlayer(&player, "Hero", 100, 20);
    initializeEnemy(&enemies[0], "Goblin", 30, 10);
    initializeEnemy(&enemies[1], "Skeleton", 40, 15);
    initializeEnemy(&enemies[2], "Orc", 50, 20);
    initializeEnemy(&enemies[3], "Zombie", 35, 12);
    initializeEnemy(&enemies[4], "Dragon", 80, 25);

    printPlayerStatus(&player);

    for (int i = 0; i < MAX_ENEMIES; i++) {
        battle(&player, &enemies[i]);
        if (player.health <= 0) {
            break;
        }
        collectItem(&player);
        printPlayerStatus(&player);
    }

    if (player.health > 0) {
        printf("\nCongratulations! %s has defeated all the enemies!\n", player.name);
    } else {
        printf("\nGame Over. Better luck next time!\n");
    }

    return 0;
}