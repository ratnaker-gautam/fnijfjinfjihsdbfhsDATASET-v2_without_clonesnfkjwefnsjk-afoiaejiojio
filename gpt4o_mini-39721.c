//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ENCOUNTERS 3

// Structure to hold the details of the dinosaur
typedef struct {
    char name[50];
    char items[MAX_ITEMS][50];
    int itemCount;
} Dinosaur;

// Function declarations
void initializeDinosaur(Dinosaur* dino, const char* name);
void showInventory(Dinosaur* dino);
void explore(Dinosaur* dino);
void encounter(Dinosaur* dino);
void pickItem(Dinosaur* dino, const char* item);

int main() {
    srand(time(NULL)); // Seed for random number generation

    Dinosaur dino;
    initializeDinosaur(&dino, "T-Rex");

    int choice;
    do {
        printf("\nWelcome to the Dinosaur Adventure Game!\n");
        printf("1. Explore\n");
        printf("2. Show Inventory\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                explore(&dino);
                break;
            case 2:
                showInventory(&dino);
                break;
            case 3:
                printf("Thank you for playing! Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}

// Initializes a dinosaur with a name
void initializeDinosaur(Dinosaur* dino, const char* name) {
    strcpy(dino->name, name);
    dino->itemCount = 0;
}

// Displays the inventory of the dinosaur
void showInventory(Dinosaur* dino) {
    printf("%s's Inventory:\n", dino->name);
    if (dino->itemCount == 0) {
        printf("No items collected yet.\n");
        return;
    }
    for (int i = 0; i < dino->itemCount; i++) {
        printf(" - %s\n", dino->items[i]);
    }
}

// Simulate the exploration of environments
void explore(Dinosaur* dino) {
    const char* environments[] = {"the jungle", "the desert", "the mountains", "the beach"};
    const char* items[] = {"a golden egg", "a rare fossil", "dinosaur bones", "a magical stone", "a mysterious artifact"};
    const int numEnvironments = sizeof(environments) / sizeof(environments[0]);
    const int numItems = sizeof(items) / sizeof(items[0]);

    printf("You venture into %s...\n", environments[rand() % numEnvironments]);
    encounter(dino);
}

// Simulate a random encounter
void encounter(Dinosaur* dino) {
    const char* encounters[MAX_ENCOUNTERS] = {"a friendly dinosaur", "an aggressive dinosaur", "a hidden cave"};
    const int encounterIndex = rand() % MAX_ENCOUNTERS;
    
    printf("You encounter %s!\n", encounters[encounterIndex]);

    if (encounterIndex == 0) {
        printf("It's friendly! You have the chance to pick up an item.\n");
        if (dino->itemCount < MAX_ITEMS) {
            const char* item = (rand() % 5) + 1 > 3 ? "a rare flower" : "a shiny stone";
            pickItem(dino, item);
        } else {
            printf("You already have too many items!\n");
        }
    } else if (encounterIndex == 1) {
        printf("It's aggressive! You must run away!\n");
    } else {
        printf("You found a hidden cave! Explore further...\n");
    }
}

// Adding an item to the dinosaur's inventory
void pickItem(Dinosaur* dino, const char* item) {
    strcpy(dino->items[dino->itemCount], item);
    dino->itemCount++;
    printf("You picked up %s!\n", item);
}