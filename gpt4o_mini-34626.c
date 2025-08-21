//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 5
#define MAX_ITEMS 3

typedef struct {
    char name[20];
    char description[100];
} Item;

typedef struct {
    char name[20];
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Location;

void initializeLocations(Location *locations) {
    strcpy(locations[0].name, "Enchanted Forest");
    strcpy(locations[0].description, "A lush forest filled with mystical creatures.");
    locations[0].itemCount = 1;
    strcpy(locations[0].items[0].name, "Magic Mushroom");
    strcpy(locations[0].items[0].description, "A glowing mushroom with healing powers.");

    strcpy(locations[1].name, "Mystical Lake");
    strcpy(locations[1].description, "A serene lake with waters that reflect the stars.");
    locations[1].itemCount = 1;
    strcpy(locations[1].items[0].name, "Crystal Water");
    strcpy(locations[1].items[0].description, "Water that can grant visions of the future.");

    strcpy(locations[2].name, "Ancient Ruins");
    strcpy(locations[2].description, "Ruins of a once-great civilization.");
    locations[2].itemCount = 2;
    strcpy(locations[2].items[0].name, "Old Coin");
    strcpy(locations[2].items[0].description, "An ancient coin worth a fortune.");
    strcpy(locations[2].items[1].name, "Magic Scroll");
    strcpy(locations[2].items[1].description, "A scroll containing powerful spells.");

    strcpy(locations[3].name, "Dragon Cave");
    strcpy(locations[3].description, "Home of a fierce dragon.");
    locations[3].itemCount = 0;

    strcpy(locations[4].name, "Wizard's Tower");
    strcpy(locations[4].description, "A tall tower where a wise wizard resides.");
    locations[4].itemCount = 1;
    strcpy(locations[4].items[0].name, "Wizard's Staff");
    strcpy(locations[4].items[0].description, "A staff that enhances magical abilities.");
}

void displayLocation(Location location) {
    printf("You are at the %s.\n", location.name);
    printf("%s\n", location.description);
    if (location.itemCount > 0) {
        printf("Items available:\n");
        for (int i = 0; i < location.itemCount; i++) {
            printf("- %s: %s\n", location.items[i].name, location.items[i].description);
        }
    } else {
        printf("There are no items here.\n");
    }
}

void takeAction(Location *currentLocation) {
    char action[20];
    printf("What do you want to do? (explore/take item): ");
    scanf("%s", action);

    if (strcmp(action, "explore") == 0) {
        printf("You explore the area and find nothing more.\n");
    } else if (strcmp(action, "take") == 0) {
        if (currentLocation->itemCount > 0) {
            printf("You take the %s.\n", currentLocation->items[0].name);
            currentLocation->itemCount--;
            printf("You now have %d item(s) left in this location.\n", currentLocation->itemCount);
        } else {
            printf("There are no items to take here.\n");
        }
    } else {
        printf("Invalid action. Please try again.\n");
    }
}

int main() {
    Location locations[MAX_LOCATIONS];
    initializeLocations(locations);
    
    char command[20];
    int currentLocationIndex = 0;

    printf("Welcome to the Magical Adventure Game!\n");
    printf("Type 'help' for a list of commands.\n");

    while (1) {
        displayLocation(locations[currentLocationIndex]);

        printf("What would you like to do? (go <number>, action, quit): ");
        scanf("%s", command);

        if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else if (strcmp(command, "help") == 0) {
            printf("Commands:\n");
            printf("  go <number> - Move to another location (0-%d)\n", MAX_LOCATIONS - 1);
            printf("  action - Interact with the current location\n");
            printf("  quit - Exit the game\n");
        } else if (strncmp(command, "go", 2) == 0) {
            int locationNumber = command[3] - '0';
            if (locationNumber >= 0 && locationNumber < MAX_LOCATIONS) {
                currentLocationIndex = locationNumber;
            } else {
                printf("Invalid location number. Please try again.\n");
            }
        } else if (strcmp(command, "action") == 0) {
            takeAction(&locations[currentLocationIndex]);
        } else {
            printf("Invalid command. Type 'help' for a list of commands.\n");
        }
    }
    
    return 0;
}