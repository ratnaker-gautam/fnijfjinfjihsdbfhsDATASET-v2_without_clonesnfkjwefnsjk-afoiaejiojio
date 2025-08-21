//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_HEALTH 100
#define MAX_STRENGTH 20
#define MAX_ENEMIES 5
#define MAX_ITEMS 3
#define MAX_LOCATION_DESC 512

typedef struct {
    char name[50];
    int health;
    int strength;
} Player;

typedef struct {
    char name[50];
    int health;
    int strength;
} Enemy;

typedef struct {
    char name[50];
    char description[MAX_LOCATION_DESC];
} Item;

typedef struct {
    char description[MAX_LOCATION_DESC];
    Enemy enemies[MAX_ENEMIES];
    Item items[MAX_ITEMS];
    int enemyCount;
    int itemCount;
} Location;

// Function prototypes
void initializePlayer(Player *player);
void displayStats(Player player);
void generateEnemy(Enemy *enemy);
void generateItem(Item *item);
void explore(Player *player, Location *currentLocation);
void combat(Player *player, Enemy *enemy);
void loot(Player *player, Item *item);
void displayLocation(Location location);

int main() {
    Player player;
    initializePlayer(&player);

    Location forest;
    strcpy(forest.description, "You are in a dark and mysterious forest. There are strange noises all around.");
    
    // Generate random enemies and items in the forest
    srand(time(0));
    forest.enemyCount = rand() % (MAX_ENEMIES + 1);
    forest.itemCount = rand() % (MAX_ITEMS + 1);
    for (int i = 0; i < forest.enemyCount; i++) generateEnemy(&forest.enemies[i]);
    for (int i = 0; i < forest.itemCount; i++) generateItem(&forest.items[i]);

    printf("Welcome to the Mysterious Forest Adventure!\n");

    while (player.health > 0) {
        displayStats(player);
        printf("%s\n", forest.description);
        printf("Enemies present: %d\n", forest.enemyCount);
        printf("Items present: %d\n", forest.itemCount);
        
        explore(&player, &forest);
    }

    printf("Game Over! You have fallen into the depths of the forest.\n");
    return 0;
}

void initializePlayer(Player *player) {
    strcpy(player->name, "Hero");
    player->health = MAX_HEALTH;
    player->strength = (rand() % MAX_STRENGTH) + 5;
}

void displayStats(Player player) {
    printf("\n----- Player Stats -----\n");
    printf("Name: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Strength: %d\n", player.strength);
    printf("------------------------\n");
}

void generateEnemy(Enemy *enemy) {
    const char *enemyNames[] = {"Goblin", "Troll", "Wolf", "Bandit", "Dragon"};
    int index = rand() % 5;
    strcpy(enemy->name, enemyNames[index]);
    enemy->health = (rand() % 40) + 10;
    enemy->strength = (rand() % 10) + 5;
    printf("A wild %s appears!\n", enemy->name);
}

void generateItem(Item *item) {
    const char *itemNames[] = {"Health Potion", "Sword of Destiny", "Magic Scroll"};
    const char *itemDescriptions[] = {
        "An elixir that restores 20 health.",
        "A powerful sword with enhanced strength.",
        "A scroll that conjures aid in battle."
    };
    
    int index = rand() % 3;
    strcpy(item->name, itemNames[index]);
    strcpy(item->description, itemDescriptions[index]);
    printf("You found a %s!\n", item->name);
}

void explore(Player *player, Location *currentLocation) {
    char action[20];
    printf("What would you like to do? (explore / loot / exit): ");
    scanf("%s", action);

    if (strcmp(action, "explore") == 0) {
        if (currentLocation->enemyCount > 0) {
            combat(player, &currentLocation->enemies[--currentLocation->enemyCount]);
        } else {
            printf("No enemies left to fight!\n");
        }
    } else if (strcmp(action, "loot") == 0) {
        if (currentLocation->itemCount > 0) {
            loot(player, &currentLocation->items[--currentLocation->itemCount]);
        } else {
            printf("No items left to loot!\n");
        }
    } else if (strcmp(action, "exit") == 0) {
        printf("Exiting the game. Farewell, brave hero!\n");
        exit(0);
    } else {
        printf("Invalid action! Try again.\n");
    }
}

void combat(Player *player, Enemy *enemy) {
    printf("You engage in combat with the %s!\n", enemy->name);
    while (player->health > 0 && enemy->health > 0) {
        enemy->health -= player->strength;
        printf("You hit the %s for %d damage!\n", enemy->name, player->strength);
        
        if (enemy->health > 0) {
            player->health -= enemy->strength;
            printf("The %s hits you for %d damage!\n", enemy->name, enemy->strength);
        }
    }
    
    if (player->health <= 0) {
        printf("You were defeated by the %s!\n", enemy->name);
    } else {
        printf("You defeated the %s!\n", enemy->name);
    }
}

void loot(Player *player, Item *item) {
    printf("You looted a %s!\n", item->name);
    if (strcmp(item->name, "Health Potion") == 0) {
        player->health += 20;
        if (player->health > MAX_HEALTH) player->health = MAX_HEALTH;
        printf("You restored 20 health! Current health: %d\n", player->health);
    } else if (strcmp(item->name, "Sword of Destiny") == 0) {
        player->strength += 5;
        printf("Your strength increased by 5! Current strength: %d\n", player->strength);
    } else if (strcmp(item->name, "Magic Scroll") == 0) {
        printf("You read the scroll and feel a surge of power!\n");
        // Add enhancements to player or further effects if desired.
    }
}