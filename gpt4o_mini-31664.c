//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOCATIONS 10
#define NAME_LEN 50

typedef struct {
    char name[NAME_LEN];
    float x; // X coordinate in the neon-lit city
    float y; // Y coordinate in the neon-lit city
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} CityMap;

void initCityMap(CityMap *map) {
    map->count = 0;

    // Adding some cyberpunk themed locations
    strcpy(map->locations[map->count++].name, "Neon Plaza");
    map->locations[map->count - 1].x = 1.0;
    map->locations[map->count - 1].y = 1.0;

    strcpy(map->locations[map->count++].name, "Hacker's Alley");
    map->locations[map->count - 1].x = 2.5;
    map->locations[map->count - 1].y = 3.0;

    strcpy(map->locations[map->count++].name, "Cybernetic Market");
    map->locations[map->count - 1].x = 4.8;
    map->locations[map->count - 1].y = 0.5;

    strcpy(map->locations[map->count++].name, "Darknet District");
    map->locations[map->count - 1].x = 5.1;
    map->locations[map->count - 1].y = 4.4;

    strcpy(map->locations[map->count++].name, "Rebel HQ");
    map->locations[map->count - 1].x = 3.3;
    map->locations[map->count - 1].y = 2.9;

    strcpy(map->locations[map->count++].name, "NeuroNet Spa");
    map->locations[map->count - 1].x = 3.5;
    map->locations[map->count - 1].y = 1.2;

    strcpy(map->locations[map->count++].name, "Street Vendor");
    map->locations[map->count - 1].x = 2.0;
    map->locations[map->count - 1].y = 5.0;

    strcpy(map->locations[map->count++].name, "Augmented Reality Park");
    map->locations[map->count - 1].x = 4.0;
    map->locations[map->count - 1].y = 3.5;

    strcpy(map->locations[map->count++].name, "The Neon Dungeon");
    map->locations[map->count - 1].x = 1.2;
    map->locations[map->count - 1].y = 4.5;

    strcpy(map->locations[map->count++].name, "Quantum Café");
    map->locations[map->count - 1].x = 0.5;
    map->locations[map->count - 1].y = 1.0;
}

void printLocations(CityMap *map) {
    printf("------ Cyberpunk City Map ------\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d: %s (%.1f, %.1f)\n", i + 1, map->locations[i].name, map->locations[i].x, map->locations[i].y);
    }
    printf("-------------------------------\n");
}

float calculateDistance(float x1, float y1, float x2, float y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

void navigate(CityMap *map) {
    int start, end;

    printf("Enter your current location number: ");
    scanf("%d", &start);
    printf("Enter your destination number: ");
    scanf("%d", &end);
    
    // Adjusting for zero-index
    start--;
    end--;

    if (start < 0 || start >= map->count || end < 0 || end >= map->count) {
        printf("Invalid location number. Navigation failed.\n");
        return;
    }

    float distance = calculateDistance(map->locations[start].x, map->locations[start].y,
                                        map->locations[end].x, map->locations[end].y);
    printf("Navigating from %s to %s...\n", map->locations[start].name, map->locations[end].name);
    printf("Distance to cover: %.2f units.\n", distance);
    
    printf("Time to reach destination: %.2f seconds at 1 unit/second.\n", distance);
}

int main() {
    CityMap map;
    initCityMap(&map);
    char choice[3];

    printf("Welcome to the Cyberpunk GPS Navigator!\n");
    
    do {
        printLocations(&map);
        navigate(&map);
        
        printf("Do you want to navigate again? (yes/no): ");
        scanf("%s", choice);
    } while (strcmp(choice, "yes") == 0 || strcmp(choice, "y") == 0);

    printf("Thank you for using the Cyberpunk GPS Navigator. Stay safe in the neon lights!\n");

    return 0;
}