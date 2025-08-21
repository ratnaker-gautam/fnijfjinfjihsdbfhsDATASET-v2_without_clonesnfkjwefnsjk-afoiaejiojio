//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int x; // X position on the field
    int y; // Y position on the field
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Kingdom;

// Function to initialize the kingdom with some locations
void initKingdom(Kingdom *kingdom) {
    strcpy(kingdom->locations[0].name, "Castle of the King");
    kingdom->locations[0].x = 0;
    kingdom->locations[0].y = 0;

    strcpy(kingdom->locations[1].name, "Village of the Peasants");
    kingdom->locations[1].x = 10;
    kingdom->locations[1].y = 5;

    strcpy(kingdom->locations[2].name, "Dark Forest");
    kingdom->locations[2].x = 5;
    kingdom->locations[2].y = 10;

    strcpy(kingdom->locations[3].name, "Mountain of Giants");
    kingdom->locations[3].x = 15;
    kingdom->locations[3].y = 20;

    strcpy(kingdom->locations[4].name, "Rippling River");
    kingdom->locations[4].x = 8;
    kingdom->locations[4].y = 12;

    kingdom->count = 5; // Total initialized locations
}

// Function to calculate the distance between two locations
double calculateDistance(Location *loc1, Location *loc2) {
    return sqrt((loc1->x - loc2->x) * (loc1->x - loc2->x) + 
                (loc1->y - loc2->y) * (loc1->y - loc2->y));
}

// Function to find the closest location to the given location
void findClosestLocation(Kingdom *kingdom, Location *current) {
    double minDistance = -1;
    Location closestLocation;

    for (int i = 0; i < kingdom->count; i++) {
        double distance = calculateDistance(current, &kingdom->locations[i]);
        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            closestLocation = kingdom->locations[i];
        }
    }
    
    printf("The closest location from %s is %s at distance %.2f.\n",
           current->name, closestLocation.name, minDistance);
}

// Function to display all locations in the kingdom
void displayLocations(Kingdom *kingdom) {
    printf("The Kingdom has the following locations:\n");
    for (int i = 0; i < kingdom->count; i++) {
        printf("%d: %s (X: %d, Y: %d)\n", i + 1, kingdom->locations[i].name,
               kingdom->locations[i].x, kingdom->locations[i].y);
    }
}

// Main function serving as a navigation simulator
int main() {
    Kingdom myKingdom;
    initKingdom(&myKingdom);

    char command[10];
    
    printf("Welcome to the Kingdom Navigation Simulation!\n");
    printf("Type 'list' to see the locations or 'navigate' to find the closest location.\n");
    
    while (1) {
        printf("\nEnter command: ");
        scanf("%s", command);
        
        if (strcmp(command, "list") == 0) {
            displayLocations(&myKingdom);
        } else if (strcmp(command, "navigate") == 0) {
            int index;
            printf("Choose a location by its number to find the closest location: ");
            scanf("%d", &index);
            if (index < 1 || index > myKingdom.count) {
                printf("Invalid location number. Please try again.\n");
                continue;
            }
            findClosestLocation(&myKingdom, &myKingdom.locations[index - 1]);
        } else if (strcmp(command, "exit") == 0) {
            printf("Farewell, brave traveler!\n");
            break;
        } else {
            printf("Invalid command. Type 'list', 'navigate', or 'exit'.\n");
        }
    }

    return 0;
}