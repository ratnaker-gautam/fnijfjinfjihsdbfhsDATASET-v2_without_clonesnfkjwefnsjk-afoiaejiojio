//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_PLANTS 3
#define MAX_CREATURES 3

typedef struct {
    char name[30];
    int energy;
} Item;

typedef struct {
    char name[30];
    char interaction[100];
} Plant;

typedef struct {
    char name[30];
    char description[100];
} Creature;

void initializeItems(Item items[]) {
    strcpy(items[0].name, "Magic Seed");
    items[0].energy = 5;

    strcpy(items[1].name, "Healing Herb");
    items[1].energy = 10;

    strcpy(items[2].name, "Mystic Flower");
    items[2].energy = 15;

    strcpy(items[3].name, "Ancient Root");
    items[3].energy = 20;

    strcpy(items[4].name, "Faerie Dust");
    items[4].energy = 25;
}

void initializePlants(Plant plants[]) {
    strcpy(plants[0].name, "Whispering Willow");
    strcpy(plants[0].interaction, "The tree whispers secrets of the garden to you.");

    strcpy(plants[1].name, "Radiant Rose");
    strcpy(plants[1].interaction, "The vibrant rose shines brightly, filling you with energy.");

    strcpy(plants[2].name, "Singing Sunflower");
    strcpy(plants[2].interaction, "The sunflower sings a melody that brings a smile to your heart.");
}

void initializeCreatures(Creature creatures[]) {
    strcpy(creatures[0].name, "Gentle Rabbit");
    strcpy(creatures[0].description, "A soft, fluffy rabbit hops by, looking for snacks.");

    strcpy(creatures[1].name, "Wise Owl");
    strcpy(creatures[1].description, "An owl perches nearby, watching the garden with sage eyes.");

    strcpy(creatures[2].name, "Playful Squirrel");
    strcpy(creatures[2].description, "A curious squirrel scurries around, ready for an adventure.");
}

void displayInventory(Item inventory[], int size) {
    printf("\nYour Inventory:\n");
    for (int i = 0; i < size; i++) {
        if (strlen(inventory[i].name) > 0) {
            printf("- %s (Energy: %d)\n", inventory[i].name, inventory[i].energy);
        }
    }
}

void interactWithPlant(Plant plant) {
    printf("\nYou approach the %s.\n", plant.name);
    printf("%s\n", plant.interaction);
}

void interactWithCreature(Creature creature) {
    printf("\nYou see a %s.\n", creature.name);
    printf("%s\n", creature.description);
}

int main() {
    Item items[MAX_ITEMS];
    Plant plants[MAX_PLANTS];
    Creature creatures[MAX_CREATURES];
    Item inventory[MAX_ITEMS] = {{"", 0}, {"", 0}, {"", 0}, {"", 0}, {"", 0}};
    int inventory_count = 0;

    initializeItems(items);
    initializePlants(plants);
    initializeCreatures(creatures);

    char choice[10];
    srand(time(NULL));

    printf("Welcome to the Mystical Garden Adventure!\n");
    printf("In this quiet garden, you'll meet magical plants and charming creatures.\n");

    while (1) {
        printf("\nWhat would you like to do? (explore, inventory, exit): ");
        scanf("%s", choice);

        if (strcmp(choice, "explore") == 0) {
            int event = rand() % 2; // Randomly decide plant or creature interaction
            if (event == 0) {
                int plant_choice = rand() % MAX_PLANTS;
                interactWithPlant(plants[plant_choice]);
            } else {
                int creature_choice = rand() % MAX_CREATURES;
                interactWithCreature(creatures[creature_choice]);
            }
        } else if (strcmp(choice, "inventory") == 0) {
            displayInventory(inventory, MAX_ITEMS);
        } else if (strcmp(choice, "exit") == 0) {
            printf("Thank you for visiting the Mystical Garden. Until next time!\n");
            break;
        } else {
            printf("Invalid option. Please try again.\n");
        }

        // Picking up items logic
        if (inventory_count < MAX_ITEMS) {
            printf("You find an item: %s. Do you want to pick it up? (yes/no): ", items[rand() % MAX_ITEMS].name);
            scanf("%s", choice);
            if (strcmp(choice, "yes") == 0) {
                strcpy(inventory[inventory_count].name, items[rand() % MAX_ITEMS].name);
                inventory[inventory_count].energy = items[rand() % MAX_ITEMS].energy;
                inventory_count++;
                printf("You picked up the item!\n");
            }
        } else {
            printf("Your inventory is full!\n");
        }
    }
    
    return 0;
}