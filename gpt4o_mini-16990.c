//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_ITEMS 10

typedef struct {
    char name[20];
    int acquired;
} Item;

typedef struct {
    char description[256];
    Item items[MAX_ITEMS];
    int itemCount;
} Location;

void initializeGame(Location *locations) {
    // Initialize locations
    strcpy(locations[0].description, "You are in a dark cave. There are paths to the north and east.");
    strcpy(locations[1].description, "You are in a forest clearing. A path heads south.");
    strcpy(locations[2].description, "You find yourself at the edge of a majestic waterfall.");
    
    // Initialize items
    strcpy(locations[0].items[0].name, "Lantern");
    locations[0].items[0].acquired = 0; // Not acquired

    strcpy(locations[1].items[0].name, "Map");
    locations[1].items[0].acquired = 0; // Not acquired

    strcpy(locations[2].items[0].name, "Gemstone");
    locations[2].items[0].acquired = 0; // Not acquired
    
    // Set the item counts
    locations[0].itemCount = 1;
    locations[1].itemCount = 1;
    locations[2].itemCount = 1;
}

void displayLocation(Location current) {
    printf("%s\n", current.description);
    for (int i = 0; i < current.itemCount; i++) {
        if (!current.items[i].acquired) {
            printf("You see a %s here.\n", current.items[i].name);
        }
    }
}

void handleInput(char *input, int *currentLocation, Location *locations) {
    if (strcmp(input, "go north") == 0 && *currentLocation == 0) {
        *currentLocation = 1; // Move to location 1
    } else if (strcmp(input, "go east") == 0 && *currentLocation == 0) {
        *currentLocation = 2; // Move to location 2
    } else if (strcmp(input, "go south") == 0 && *currentLocation == 1) {
        *currentLocation = 0; // Move back to location 0
    } else if (strcmp(input, "take lantern") == 0 && *currentLocation == 0) {
        if (!locations[0].items[0].acquired) {
            locations[0].items[0].acquired = 1; // Item acquired
            printf("You have taken the lantern.\n");
        } else {
            printf("You already have the lantern.\n");
        }
    } else if (strcmp(input, "take map") == 0 && *currentLocation == 1) {
        if (!locations[1].items[0].acquired) {
            locations[1].items[0].acquired = 1; // Item acquired
            printf("You have taken the map.\n");
        } else {
            printf("You already have the map.\n");
        }
    } else if (strcmp(input, "take gemstone") == 0 && *currentLocation == 2) {
        if (!locations[2].items[0].acquired) {
            locations[2].items[0].acquired = 1; // Item acquired
            printf("You have taken the gemstone.\n");
        } else {
            printf("You already have the gemstone.\n");
        }
    } else if (strcmp(input, "quit") == 0) {
        printf("Thanks for playing!\n");
        exit(0);
    } else {
        printf("I don't understand that command.\n");
    }
}

int main() {
    char input[MAX_INPUT];
    int currentLocation = 0;
    Location locations[3];

    initializeGame(locations);

    printf("Welcome to the Adventure Game!\n");
    
    while (1) {
        displayLocation(locations[currentLocation]);
        printf("> ");
        
        if (fgets(input, sizeof(input), stdin) != NULL) {
            input[strcspn(input, "\n")] = 0; // Remove newline character
            handleInput(input, &currentLocation, locations);
        } else {
            printf("Error reading input.\n");
        }
    }
    
    return 0;
}