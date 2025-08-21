//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_INVENTORY 5
#define MAX_LOCATIONS 5

typedef struct {
    char name[20];
    int health;
    int attack;
} Character;

typedef struct {
    char name[20];
    int damage;
} Monster;

typedef struct {
    char name[20];
    char description[100];
} Location;

typedef struct {
    char items[MAX_INVENTORY][20];
    int itemCount;
} Inventory;

Character player;
Location locations[MAX_LOCATIONS];
Inventory inventory;

void initGame() {
    strcpy(player.name, "Hero");
    player.health = 100;
    player.attack = 20;

    strcpy(locations[0].name, "Forest");
    strcpy(locations[0].description, "A dark and creepy forest.");
    
    strcpy(locations[1].name, "Cave");
    strcpy(locations[1].description, "A damp and chilly cave.");
    
    strcpy(locations[2].name, "Castle");
    strcpy(locations[2].description, "An ancient castle filled with treasures.");
    
    strcpy(locations[3].name, "Village");
    strcpy(locations[3].description, "A peaceful village with friendly people.");
    
    strcpy(locations[4].name, "Mountain");
    strcpy(locations[4].description, "A tall mountain with a breathtaking view.");
  
    inventory.itemCount = 0;
}

void displayStatus() {
    printf("Character: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Attack: %d\n", player.attack);
    printf("Inventory: ");
    for (int i = 0; i < inventory.itemCount; i++) {
        printf("%s ", inventory.items[i]);
    }
    printf("\n");
}

void displayLocations() {
    printf("Available Locations:\n");
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        printf("%d. %s - %s\n", i + 1, locations[i].name, locations[i].description);
    }
}

void addItemToInventory(const char *item) {
    if (inventory.itemCount < MAX_INVENTORY) {
        strcpy(inventory.items[inventory.itemCount], item);
        inventory.itemCount++;
        printf("You have picked up: %s\n", item);
    } else {
        printf("Your inventory is full!\n");
    }
}

void encounterMonster() {
    Monster goblin = {"Goblin", 15};
    printf("A wild %s appears!\n", goblin.name);
  
    while (player.health > 0 && goblin.damage > 0) {
        printf("You attack the %s! It takes %d damage.\n", goblin.name, player.attack);
        goblin.damage -= player.attack;
        if (goblin.damage > 0) {
            printf("The %s attacks! You take %d damage.\n", goblin.name, goblin.damage);
            player.health -= goblin.damage;
        }
    }
  
    if (player.health > 0) {
        printf("You have defeated the %s!\n", goblin.name);
        addItemToInventory("Goblin Loot");
    } else {
        printf("You have been defeated.\n");
        exit(0);
    }
}

void exploreLocation(int locationIndex) {
    printf("You are now in %s.\n", locations[locationIndex].name);
    encounterMonster();
}

void startGame() {
    initGame();
    char choice[10];
    
    while (player.health > 0) {
        displayStatus();
        displayLocations();
        printf("Choose a location to explore (1-%d): ", MAX_LOCATIONS);
        fgets(choice, 10, stdin);
        
        int loc = atoi(choice);
        if (loc >= 1 && loc <= MAX_LOCATIONS) {
            exploreLocation(loc - 1);
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
}

int main() {
    startGame();
    return 0;
}