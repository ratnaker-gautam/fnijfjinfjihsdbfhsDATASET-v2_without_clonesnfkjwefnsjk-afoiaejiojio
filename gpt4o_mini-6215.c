//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_ENEMIES 10
#define MAX_ITEMS 5

typedef struct {
    char name[30];
    int health;
    int attack;
} Enemy;

typedef struct {
    char name[30];
    int healing;
} Item;

typedef struct {
    char name[30];
    int health;
    int attack;
    Item inventory[MAX_ITEMS];
    int itemCount;
} Player;

void initializeEnemies(Enemy enemies[], int count) {
    const char *names[] = {"Goblin", "Orc", "Troll", "Skeleton", "Vampire"};
    for (int i = 0; i < count; i++) {
        snprintf(enemies[i].name, sizeof(enemies[i].name), "%s %d", names[i % 5], i / 5 + 1);
        enemies[i].health = rand() % 50 + 30; // Health between 30 and 80
        enemies[i].attack = rand() % 10 + 5;  // Attack between 5 and 15
    }
}

void createPlayer(Player *player, char *name) {
    snprintf(player->name, sizeof(player->name), "%s", name);
    player->health = MAX_HEALTH;
    player->attack = 10;
    player->itemCount = 0;
}

void addItemToPlayer(Player *player, Item item) {
    if (player->itemCount < MAX_ITEMS) {
        player->inventory[player->itemCount++] = item;
    } else {
        printf("Inventory full!\n");
    }
}

void displayPlayerStatus(Player *player) {
    printf("Player: %s, Health: %d, Attack: %d\n", player->name, player->health, player->attack);
    printf("Items:\n");
    for (int i = 0; i < player->itemCount; i++) {
        printf("  %d: %s (Healing: %d)\n", i + 1, player->inventory[i].name, player->inventory[i].healing);
    }
}

void encounterEnemy(Player *player, Enemy *enemy) {
    printf("You encountered a wild %s!\n", enemy->name);
    
    while (player->health > 0 && enemy->health > 0) {
        printf("You attack %s for %d damage!\n", enemy->name, player->attack);
        enemy->health -= player->attack;
        
        if (enemy->health <= 0) {
            printf("You defeated %s!\n", enemy->name);
            return;
        }

        printf("%s attacks you for %d damage!\n", enemy->name, enemy->attack);
        player->health -= enemy->attack;

        if (player->health <= 0) {
            printf("You have been defeated by %s...\n", enemy->name);
        }

        displayPlayerStatus(player);
    }
}

void useItem(Player *player, int itemIndex) {
    if (itemIndex < 0 || itemIndex >= player->itemCount) {
        printf("Invalid item selection!\n");
        return;
    }

    Item item = player->inventory[itemIndex];
    player->health += item.healing;
    if (player->health > MAX_HEALTH) {
        player->health = MAX_HEALTH;
    }

    printf("You used %s and healed for %d. Current Health: %d\n", item.name, item.healing, player->health);
    
    // Remove the item from the inventory
    for (int i = itemIndex; i < player->itemCount - 1; i++) {
        player->inventory[i] = player->inventory[i + 1];
    }
    player->itemCount--;
}

void printInstructions() {
    printf("Instructions:\n");
    printf("1 - Attack the enemy\n");
    printf("2 - Use an item\n");
    printf("3 - Status\n");
    printf("0 - Exit\n");
}

int main() {
    srand(time(NULL));
    Player player;
    Enemy enemies[MAX_ENEMIES];
    
    createPlayer(&player, "Lovelace");
    initializeEnemies(enemies, MAX_ENEMIES);
    
    Item healthPotion = {"Health Potion", 20};
    addItemToPlayer(&player, healthPotion);
    
    int choice;
    do {
        printInstructions();
        printf("Choose an action: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                encounterEnemy(&player, &enemies[rand() % MAX_ENEMIES]);
                break;
            case 2:
                printf("Select an item to use (1 to %d): ", player.itemCount);
                int itemChoice;
                scanf("%d", &itemChoice);
                useItem(&player, itemChoice - 1);
                break;
            case 3:
                displayPlayerStatus(&player);
                break;
            case 0:
                printf("Exiting the game. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0 && player.health > 0);
    
    if (player.health <= 0) {
        printf("Game Over! You have no health left.\n");
    }

    return 0;
}