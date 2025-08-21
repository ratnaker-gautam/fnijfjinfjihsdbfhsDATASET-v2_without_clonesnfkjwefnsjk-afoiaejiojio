//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int x, y; // Coordinates
} City;

typedef struct {
    City cities[MAX_CITIES];
    int cityCount;
} Map;

// Function to initialize the map with cities
void initializeMap(Map *map) {
    strcpy(map->cities[0].name, "Verona");
    map->cities[0].x = 0; map->cities[0].y = 0;

    strcpy(map->cities[1].name, "Mantua");
    map->cities[1].x = 5; map->cities[1].y = 5;

    strcpy(map->cities[2].name, "Capulet");
    map->cities[2].x = 2; map->cities[2].y = 8;

    strcpy(map->cities[3].name, "Montague");
    map->cities[3].x = 7; map->cities[3].y = 2;

    map->cityCount = 4;
}

// Function to calculate the distance between two cities
float calculateDistance(City a, City b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

// Function to print the available cities
void displayCities(Map *map) {
    printf("In fair Verona, we find the cities that dwell:\n");
    for (int i = 0; i < map->cityCount; i++) {
        printf("%d. %s\n", i + 1, map->cities[i].name);
    }
}

// Function to navigate Romeo and Juliet
void navigate(Map *map) {
    int currentCityIndex = 0; // Starting at Verona
    char destination[NAME_LENGTH];

    printf("Romeo: 'Juliet, wherefore art thou navigating?'\n");

    while (1) {
        displayCities(map);
        printf("Romeo: 'Which city should we embark to? '");
        fgets(destination, NAME_LENGTH, stdin);
        destination[strcspn(destination, "\n")] = 0; // Remove newline character

        // Check if the destination exists
        int destinationIndex = -1;
        for (int i = 0; i < map->cityCount; i++) {
            if (strcmp(destination, map->cities[i].name) == 0) {
                destinationIndex = i;
                break;
            }
        }

        // If destination found, navigate
        if (destinationIndex != -1) {
            printf("Juliet: 'O Romeo, I come to thee swiftly!'\n");

            float distance = calculateDistance(map->cities[currentCityIndex], map->cities[destinationIndex]);
            printf("The distance from %s to %s is %.2f miles.\n", map->cities[currentCityIndex].name, 
                map->cities[destinationIndex].name, distance);
            currentCityIndex = destinationIndex;

            printf("Romeo and Juliet have arrived at %s!\n", map->cities[currentCityIndex].name);
            printf("Enter 'exit' to leave, or continue navigating:\n");
        } else if (strcmp(destination, "exit") == 0) {
            printf("Romeo: 'Good night, Juliet! Till we meet again.'\n");
            break; // Exit the program
        } else {
            printf("Alas, we know not of this realm!\n");
        }
    }
}

int main() {
    Map map;
    initializeMap(&map);
    navigate(&map);
    return 0;
}