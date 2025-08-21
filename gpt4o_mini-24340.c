//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_ITEMS 3

typedef struct {
    char name[20];
    char description[100];
    int hasItem;
} Planet;

typedef struct {
    char name[20];
    char effect[100];
} Item;

void displayIntro() {
    printf("Welcome to the Space Adventure!\n");
    printf("You are an intergalactic explorer traveling through the cosmos.\n");
    printf("Explore different planets, collect items, and face challenges.\n");
}

void populatePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Mars");
    strcpy(planets[0].description, "A red planet with dusty terrain.");
    planets[0].hasItem = 1;

    strcpy(planets[1].name, "Venus");
    strcpy(planets[1].description, "A hot and cloudy planet with acid rain.");
    planets[1].hasItem = 0;

    strcpy(planets[2].name, "Jupiter");
    strcpy(planets[2].description, "The largest planet, known for its storms.");
    planets[2].hasItem = 1;

    strcpy(planets[3].name, "Saturn");
    strcpy(planets[3].description, "Famous for its glorious rings.");
    planets[3].hasItem = 0;

    strcpy(planets[4].name, "Pluto");
    strcpy(planets[4].description, "Once a planet, now a dwarf planet in the Kuiper belt.");
    planets[4].hasItem = 1;
}

void collectItem(Item items[], int *itemCount) {
    if (*itemCount >= MAX_ITEMS) {
        printf("You cannot carry more items.\n");
    } else {
        int idx = rand() % 3; // Random item
        strcpy(items[*itemCount].name, (char*[]){"Laser Gun", "Cosmic Shield", "Healing Pod"}[idx]);
        strcpy(items[*itemCount].effect, (char*[]){"Damage to enemies", "Protection from attacks", "Restores health"}[idx]);
        (*itemCount)++;
        printf("You collected: %s - %s\n", items[*itemCount - 1].name, items[*itemCount - 1].effect);
    }
}

void explorePlanet(Planet *planet, Item items[], int *itemCount) {
    printf("You have arrived at %s.\n", planet->name);
    printf("%s\n", planet->description);
    if (planet->hasItem) {
        printf("You found an item here!\n");
        collectItem(items, itemCount);
        planet->hasItem = 0; // Item can be collected only once
    } else {
        printf("There are no items left here.\n");
    }
}

void listItems(Item items[], int itemCount) {
    if (itemCount == 0) {
        printf("You have no items.\n");
    } else {
        printf("Your items:\n");
        for (int i = 0; i < itemCount; i++) {
            printf("%d. %s - %s\n", i + 1, items[i].name, items[i].effect);
        }
    }
}

void displayMenu() {
    printf("Choose a planet to explore:\n");
    printf("1. Mars\n");
    printf("2. Venus\n");
    printf("3. Jupiter\n");
    printf("4. Saturn\n");
    printf("5. Pluto\n");
    printf("6. List Items\n");
    printf("7. Exit\n");
}

int main() {
    srand(time(NULL));
    
    Planet planets[MAX_PLANETS];
    populatePlanets(planets);
    
    Item items[MAX_ITEMS];
    int itemCount = 0;
    int choice;

    displayIntro();

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice >= 1 && choice <= MAX_PLANETS) {
            explorePlanet(&planets[choice - 1], items, &itemCount);
        } else if (choice == 6) {
            listItems(items, itemCount);
        } else if (choice != 7) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);

    printf("Thanks for playing! Safe travels!\n");
    return 0;
}