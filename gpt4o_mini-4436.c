//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void addLocation(Map* map, const char* name, double latitude, double longitude) {
    if (map->count < MAX_LOCATIONS) {
        strncpy(map->locations[map->count].name, name, MAX_NAME_LENGTH);
        map->locations[map->count].latitude = latitude;
        map->locations[map->count].longitude = longitude;
        map->count++;
    } else {
        printf("Darling, we’ve reached the maximum number of romantic spots!\n");
    }
}

void displayMap(const Map* map) {
    printf("Our Romantic Map:\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d. %s (Latitude: %.2f, Longitude: %.2f)\n",
               i + 1, map->locations[i].name,
               map->locations[i].latitude,
               map->locations[i].longitude);
    }
}

void navbar() {
    printf("\n--- GPS Navigation ---\n");
    printf("1. Display Romantic Map\n");
    printf("2. Find Best Route\n");
    printf("3. Exit\n");
    printf("-----------------------\n");
}

void romanticJourney(Map* map) {
    printf("As we navigate through the twinkling stars, where shall we go, my love?\n");
    for (int i = 0; i < map->count; i++) {
        printf("To %s perhaps? (Corresponding number: %d)\n", 
               map->locations[i].name, i + 1);
    }
    
    printf("Choose your destination by entering the number: ");
    int choice;
    scanf("%d", &choice);
    
    if (choice > 0 && choice <= map->count) {
        printf("Let’s go to %s, hand in hand, feeling the warmth of love.\n",
               map->locations[choice - 1].name);
    } else {
        printf("Oh dear, it seems our path is unclear. Let's find a star to guide us.\n");
    }
}

int main() {
    Map romanticMap;
    romanticMap.count = 0;

    addLocation(&romanticMap, "The Enchanted Forest", 34.0522, -118.2437);
    addLocation(&romanticMap, "Secret Sunset Beach", 34.0522, -118.4473);
    addLocation(&romanticMap, "Whispering Waterfall", 34.0522, -118.6745);
    addLocation(&romanticMap, "Moonlit Garden", 34.0522, -118.2431);
    
    int option;
    
    do {
        navbar();
        printf("Select an option: ");
        scanf("%d", &option);
        
        switch(option) {
            case 1:
                displayMap(&romanticMap);
                break;
            case 2:
                romanticJourney(&romanticMap);
                break;
            case 3:
                printf("Until we meet again, my love.\n");
                break;
            default:
                printf("Oh dear! That option made my heart flutter, try again.\n");
        }
    } while (option != 3);

    return 0;
}