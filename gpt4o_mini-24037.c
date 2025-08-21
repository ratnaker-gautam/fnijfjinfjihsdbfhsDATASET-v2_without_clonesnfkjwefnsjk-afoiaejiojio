//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct Location {
    char name[MAX_NAME_LENGTH];
    char description[256];
} Location;

Location locations[MAX_LOCATIONS];

void initializeLocations() {
    strcpy(locations[0].name, "Forest");
    strcpy(locations[0].description, "A lush green forest filled with ancient trees.");

    strcpy(locations[1].name, "Cave");
    strcpy(locations[1].description, "A dark and eerie cave that echoes with whispers.");

    strcpy(locations[2].name, "Village");
    strcpy(locations[2].description, "A small village with friendly inhabitants.");

    strcpy(locations[3].name, "Mountain");
    strcpy(locations[3].description, "A towering mountain that pierces the sky.");

    strcpy(locations[4].name, "River");
    strcpy(locations[4].description, "A flowing river that glistens under the sun.");

    strcpy(locations[5].name, "Castle");
    strcpy(locations[5].description, "An ancient castle with towering spires.");

    strcpy(locations[6].name, "Desert");
    strcpy(locations[6].description, "A vast desert with endless dunes of sand.");

    strcpy(locations[7].name, "Ocean");
    strcpy(locations[7].description, "A vast expanse of blue water stretching to the horizon.");

    strcpy(locations[8].name, "Swamp");
    strcpy(locations[8].description, "A murky swamp inhabited by various creatures.");

    strcpy(locations[9].name, "Sky");
    strcpy(locations[9].description, "A beautiful sky filled with clouds and endless possibilities.");
}

void displayLocations() {
    printf("Available Locations:\n");
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        printf("%d. %s\n", i + 1, locations[i].name);
    }
}

void navigateToLocation(int choice) {
    if (choice < 1 || choice > MAX_LOCATIONS) {
        printf("Invalid choice. Please select a valid location.\n");
        return;
    }

    printf("You have arrived at: %s\n", locations[choice - 1].name);
    printf("Description: %s\n", locations[choice - 1].description);
}

int main() {
    int userChoice;
    initializeLocations();

    printf("Welcome to the GPS Navigation Simulation!\n");

    while (1) {
        displayLocations();
        printf("Select a location to navigate (1-%d) or 0 to exit: ", MAX_LOCATIONS);
        scanf("%d", &userChoice);

        if (userChoice == 0) {
            printf("Exiting GPS Navigation. Safe travels!\n");
            break;
        }

        navigateToLocation(userChoice);
        printf("\n");
    }

    return 0;
}