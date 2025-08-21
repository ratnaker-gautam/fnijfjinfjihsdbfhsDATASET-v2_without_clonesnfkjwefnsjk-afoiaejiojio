//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int x;
    int y;
} Location;

Location map[MAX_LOCATIONS];
int locationCount = 0;

void addLocation(const char* name, int x, int y) {
    if (locationCount < MAX_LOCATIONS) {
        strcpy(map[locationCount].name, name);
        map[locationCount].x = x;
        map[locationCount].y = y;
        locationCount++;
    } else {
        printf("Map is full, cannot add more locations.\n");
    }
}

int getDistance(Location a, Location b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void printDirections(Location start, Location destination) {
    printf("From %s to %s:\n", start.name, destination.name);
    if (destination.x > start.x) {
        printf("Move East to x: %d\n", destination.x);
    } else if (destination.x < start.x) {
        printf("Move West to x: %d\n", destination.x);
    }

    if (destination.y > start.y) {
        printf("Move North to y: %d\n", destination.y);
    } else if (destination.y < start.y) {
        printf("Move South to y: %d\n", destination.y);
    }
}

int findLocationIndex(const char* name) {
    for (int i = 0; i < locationCount; i++) {
        if (strcmp(map[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void navigate() {
    char startName[NAME_LENGTH], destName[NAME_LENGTH];
    
    printf("Enter start location: ");
    fgets(startName, NAME_LENGTH, stdin);
    startName[strcspn(startName, "\n")] = 0;  // Remove newline character

    printf("Enter destination location: ");
    fgets(destName, NAME_LENGTH, stdin);
    destName[strcspn(destName, "\n")] = 0;  // Remove newline character

    int startIndex = findLocationIndex(startName);
    int destIndex = findLocationIndex(destName);

    if (startIndex == -1 || destIndex == -1) {
        printf("Invalid location entered.\n");
        return;
    }

    printDirections(map[startIndex], map[destIndex]);
}

void displayLocations() {
    printf("Available locations:\n");
    for (int i = 0; i < locationCount; i++) {
        printf("- %s (X: %d, Y: %d)\n", map[i].name, map[i].x, map[i].y);
    }
}

int main() {
    addLocation("Park", 1, 2);
    addLocation("Mall", 4, 3);
    addLocation("Home", 0, 0);
    addLocation("School", 2, 5);
    
    char choice[10];
    do {
        printf("\n--- GPS Navigation Simulation ---\n");
        displayLocations();
        navigate();
        
        printf("\nDo you want to navigate again? (yes/no): ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0;  // Remove newline character
        
    } while (strcmp(choice, "yes") == 0);

    printf("Exiting the GPS Navigation Simulation.\n");
    return 0;
}