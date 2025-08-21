//GPT-4o-mini DATASET v1.0 Category: Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int health;
} Creature;

typedef struct {
    Item items[MAX_ITEMS];
    int item_count;
} Inventory;

void initialize_items(Inventory* inventory) {
    strcpy(inventory->items[0].name, "Sword");
    strcpy(inventory->items[0].description, "A sharp blade.");
    strcpy(inventory->items[1].name, "Health Potion");
    strcpy(inventory->items[1].description, "Restores 20 health.");
    inventory->item_count = 2;
}

void initialize_creatures(Creature* creature) {
    strcpy(creature->name, "Goblin");
    strcpy(creature->description, "A nasty little creature.");
    creature->health = 30;
}

void print_inventory(Inventory inventory) {
    printf("You have the following items:\n");
    for (int i = 0; i < inventory.item_count; i++) {
        printf("%d. %s - %s\n", i + 1, inventory.items[i].name, inventory.items[i].description);
    }
}

void encounter_creature(Creature creature) {
    printf("You encounter a %s!\n", creature.name);
    printf("%s\n", creature.description);
    printf("Its health is %d.\n", creature.health);
}

void fight_creature(Creature* creature, Inventory* inventory) {
    // Simulate a battle with the creature
    srand(time(NULL));
    
    int player_attack = rand() % 20 + 1; // Random attack value between 1 and 20
    printf("You attack the %s for %d damage!\n", creature->name, player_attack);
    creature->health -= player_attack;

    if (creature->health > 0) {
        int creature_attack = rand() % 10 + 1; // Random attack value for the creature
        printf("The %s attacks you for %d damage!\n", creature->name, creature_attack);
    } else {
        printf("You defeated the %s!\n", creature->name);
    }
}

void use_item(Inventory* inventory) {
    if (inventory->item_count > 0) {
        printf("Choose an item to use (1-%d): ", inventory->item_count);
        int choice;
        scanf("%d", &choice);
        if (choice < 1 || choice > inventory->item_count) {
            printf("Invalid choice!\n");
            return;
        }
        choice--; // Adjust for 0-indexing
        if (strcmp(inventory->items[choice].name, "Health Potion") == 0) {
            printf("You used a Health Potion!\n");
            // Restore health logic can go here
        }
        // Remove item logic can go here (e.g., shift items)
    } else {
        printf("Your inventory is empty!\n");
    }
}

int main() {
    Inventory inventory;
    Creature creature;

    initialize_items(&inventory);
    initialize_creatures(&creature);

    char command[20];
    while (1) {
        printf("\nWhat would you like to do? (explore, inventory, quit): ");
        scanf("%s", command);
        
        if (strcmp(command, "explore") == 0) {
            encounter_creature(creature);
            printf("Do you want to fight the creature? (yes/no): ");
            char decision[4];
            scanf("%s", decision);
            if (strcmp(decision, "yes") == 0) {
                fight_creature(&creature, &inventory);
            } else {
                printf("You chose to run away!\n");
            }
        } else if (strcmp(command, "inventory") == 0) {
            print_inventory(inventory);
            use_item(&inventory);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    return 0;
}