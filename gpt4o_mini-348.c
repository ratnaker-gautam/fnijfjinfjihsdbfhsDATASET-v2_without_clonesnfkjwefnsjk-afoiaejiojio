//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50
#define GRID_SIZE 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int x;
    int y;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void initializeMap(Map *map) {
    map->count = 0;
}

void addLocation(Map *map, const char *name, int x, int y) {
    if (map->count < MAX_LOCATIONS) {
        strncpy(map->locations[map->count].name, name, MAX_NAME_LENGTH);
        map->locations[map->count].x = x;
        map->locations[map->count].y = y;
        map->count++;
    } else {
        printf("Location limit reached. Cannot add more locations.\n");
    }
}

void displayMap(Map *map) {
    printf("Current Locations on the Map:\n");
    for (int i = 0; i < map->count; i++) {
        printf("Location: %s | Coordinates: (%d, %d)\n", 
            map->locations[i].name, 
            map->locations[i].x, 
            map->locations[i].y);
    }
}

void findRoute(Map *map, const char *startName, const char *endName) {
    Location *start = NULL;
    Location *end = NULL;

    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->locations[i].name, startName) == 0) {
            start = &map->locations[i];
        }
        if (strcmp(map->locations[i].name, endName) == 0) {
            end = &map->locations[i];
        }
    }

    if (start && end) {
        printf("Finding route from %s to %s...\n", start->name, end->name);
        int distance = abs(start->x - end->x) + abs(start->y - end->y);
        printf("Distance: %d units\n", distance);
        printf("Route: ");
        if (start->x < end->x) {
            for (int i = start->x; i < end->x; i++) {
                printf("(%d, %d) -> ", i, start->y);
            }
        } else {
            for (int i = start->x; i > end->x; i--) {
                printf("(%d, %d) -> ", i, start->y);
            }
        }
        
        if (start->y < end->y) {
            for (int i = start->y; i < end->y; i++) {
                printf("(%d, %d) -> ", end->x, i);
            }
        } else {
            for (int i = start->y; i > end->y; i--) {
                printf("(%d, %d) -> ", end->x, i);
            }
        }
        printf("Arrived at (%d, %d)!\n", end->x, end->y);
    } else {
        printf("One or both locations not found.\n");
    }
}

int main() {
    Map map;
    initializeMap(&map);

    addLocation(&map, "Home", 0, 0);
    addLocation(&map, "Work", 4, 5);
    addLocation(&map, "Park", 2, 2);
    addLocation(&map, "Mall", 6, 3);
    addLocation(&map, "School", 1, 7);

    displayMap(&map);

    char start[MAX_NAME_LENGTH], end[MAX_NAME_LENGTH];
    printf("Enter start location: ");
    fgets(start, MAX_NAME_LENGTH, stdin);
    start[strcspn(start, "\n")] = '\0';  // Remove newline character

    printf("Enter destination location: ");
    fgets(end, MAX_NAME_LENGTH, stdin);
    end[strcspn(end, "\n")] = '\0';  // Remove newline character

    findRoute(&map, start, end);

    return 0;
}