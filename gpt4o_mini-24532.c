//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 50
#define NUM_LOCATIONS 5

typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
    int isVisited;
} Location;

Location locations[NUM_LOCATIONS];

void initializeLocations() {
    strcpy(locations[0].name, "Forest Entrance");
    strcpy(locations[0].description, "You stand at the entrance of a dark forest. Paths lead to the north and east.");
    locations[0].isVisited = 0; 

    strcpy(locations[1].name, "North Path");
    strcpy(locations[1].description, "The trees here are thick, and the path is narrow. You hear rustling in the bushes.");
    locations[1].isVisited = 0;

    strcpy(locations[2].name, "East Glade");
    strcpy(locations[2].description, "You arrive at a glade filled with colorful flowers and chirping birds.");
    locations[2].isVisited = 0;

    strcpy(locations[3].name, "Mysterious Cave");
    strcpy(locations[3].description, "A dark cave opens before you. You can feel a chilling breeze coming from within.");
    locations[3].isVisited = 0;

    strcpy(locations[4].name, "Enchanted Clearing");
    strcpy(locations[4].description, "In the clearing, there's a magical aura. You can feel the presence of something powerful.");
    locations[4].isVisited = 0;
}

void displayLocation(int locIndex) {
    if (locations[locIndex].isVisited == 0) {
        printf("You have entered: %s\n", locations[locIndex].name);
        printf("%s\n", locations[locIndex].description);
        locations[locIndex].isVisited = 1;
    } else {
        printf("You are in %s again.\n", locations[locIndex].name);
    }
}

int main() {
    char command[MAX_LENGTH];
    int currentLocation = 0;

    initializeLocations();

    while (1) {
        displayLocation(currentLocation);

        printf("Enter command (north/east/south/west or exit): ");
        fgets(command, MAX_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "north") == 0) {
            if (currentLocation == 0) {
                currentLocation = 1; // Move to North Path
            } else if (currentLocation == 1) {
                printf("You cannot go north; there is nothing there.\n");
            } else if (currentLocation == 2) {
                currentLocation = 4; // Move to Enchanted Clearing
            } else if (currentLocation == 3) {
                printf("You cannot go north; there is nothing there.\n");
            } else {
                printf("You cannot go north; there is nothing there.\n");
            }
        } else if (strcmp(command, "east") == 0) {
            if (currentLocation == 0) {
                currentLocation = 2; // Move to East Glade
            } else if (currentLocation == 1) {
                printf("You cannot go east; there is nothing there.\n");
            } else if (currentLocation == 2) {
                printf("You cannot go east; there is nothing there.\n");
            } else if (currentLocation == 3) {
                printf("You cannot go east; there is nothing there.\n");
            } else {
                printf("You cannot go east; there is nothing there.\n");
            }
        } else if (strcmp(command, "south") == 0) {
            if (currentLocation == 1) {
                currentLocation = 0; // Move back to Forest Entrance
            } else if (currentLocation == 2) {
                currentLocation = 0; // Move back to Forest Entrance
            } else if (currentLocation == 3) {
                printf("You cannot go south; there is nothing there.\n");
            } else if (currentLocation == 4) {
                currentLocation = 2; // Move back to East Glade
            } else {
                printf("You cannot go south; there is nothing there.\n");
            }
        } else if (strcmp(command, "west") == 0) {
            if (currentLocation == 2) {
                printf("You cannot go west; there is nothing there.\n");
            } else {
                printf("You cannot go west; there is nothing there.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    return 0;
}