//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SECTORS 5
#define MAX_ITEMS 3
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resource;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Item items[MAX_ITEMS];
    int item_count;
} Sector;

void initSector(Sector *sector, const char *name) {
    strncpy(sector->name, name, MAX_NAME_LENGTH);
    sector->item_count = 0;
}

void addItemToSector(Sector *sector, const char *item_name, int resource) {
    if (sector->item_count < MAX_ITEMS) {
        strncpy(sector->items[sector->item_count].name, item_name, MAX_NAME_LENGTH);
        sector->items[sector->item_count].resource = resource;
        sector->item_count++;
    }
}

void displaySectorItems(Sector sector) {
    printf("Items available in %s:\n", sector.name);
    for (int i = 0; i < sector.item_count; i++) {
        printf("%d. %s (Resource value: %d)\n", i + 1, sector.items[i].name, sector.items[i].resource);
    }
}

int randomPirateEncounter() {
    return rand() % 2; // 50% chance of encountering a pirate
}

void handleEncounter(int *player_resources) {
    printf("A space pirate has attacked you!\n");
    if (*player_resources > 0) {
        printf("You lost 1 resource in the battle!\n");
        (*player_resources)--;
    } else {
        printf("You have no resources to lose!\n");
    }
}

int main() {
    srand(time(NULL));
    
    int player_resources = 5;
    Sector sectors[MAX_SECTORS];

    initSector(&sectors[0], "Alpha Sector");
    addItemToSector(&sectors[0], "Fuel Cell", 3);
    addItemToSector(&sectors[0], "Food Supply", 5);
    
    initSector(&sectors[1], "Beta Sector");
    addItemToSector(&sectors[1], "Medical Kit", 4);
    addItemToSector(&sectors[1], "Oxygen Tank", 2);
    
    initSector(&sectors[2], "Gamma Sector");
    addItemToSector(&sectors[2], "Laser Gun", 8);
    
    initSector(&sectors[3], "Delta Sector");
    addItemToSector(&sectors[3], "Space Suit", 7);
   
    initSector(&sectors[4], "Epsilon Sector");
    addItemToSector(&sectors[4], "Repair Module", 6);
    
    int current_sector = 0;
    char choice;

    while (1) {
        printf("You are in %s. Resources: %d\n", sectors[current_sector].name, player_resources);
        displaySectorItems(sectors[current_sector]);

        printf("Enter 'e' to explore a new sector, 'q' to quit: ");
        scanf(" %c", &choice);

        if (choice == 'q') {
            printf("Thank you for playing the Space Adventure!\n");
            break;
        } else if (choice == 'e') {
            if (randomPirateEncounter()) {
                handleEncounter(&player_resources);
            }
            current_sector = (current_sector + 1) % MAX_SECTORS; // move to next sector
        } else {
            printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}