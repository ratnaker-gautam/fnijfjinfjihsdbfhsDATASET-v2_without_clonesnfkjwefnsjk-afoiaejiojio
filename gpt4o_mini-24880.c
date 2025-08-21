//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_POINTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float x, y; // coordinates
} Location;

typedef struct {
    Location points[MAX_POINTS];
    int size;
} Map;

// Function prototypes
void addLocation(Map *map, const char *name, float x, float y);
float calculateDistance(Location a, Location b);
void findShortestPath(Map *map, Location start, Location end);
void printLocations(Map *map);
void romanticEncounter(Location romeo, Location juliet);

int main() {
    Map map;
    map.size = 0;

    // Adding locations to represent Capulet and Montague houses
    addLocation(&map, "Capulet's House", 3.0, 4.0);
    addLocation(&map, "Montague's House", 10.0, 12.0);
    
    // Adding points in Verona
    addLocation(&map, "Verona Square", 5.0, 7.0);
    addLocation(&map, "The Balcony", 7.0, 9.0);
    addLocation(&map, "Market Place", 6.0, 5.0);
    addLocation(&map, "Friar Laurence's Cell", 8.0, 3.0);

    // Print all locations
    printf("Locations in Verona:\n");
    printLocations(&map);

    Location romeo = map.points[1]; // Montague's House
    Location juliet = map.points[0]; // Capulet's House

    // Find the path from Romeo to Juliet
    findShortestPath(&map, romeo, juliet);

    // Simulating their encounter
    romanticEncounter(romeo, juliet);

    return 0;
}

void addLocation(Map *map, const char *name, float x, float y) {
    if (map->size < MAX_POINTS) {
        strncpy(map->points[map->size].name, name, MAX_NAME_LENGTH);
        map->points[map->size].x = x;
        map->points[map->size].y = y;
        map->size++;
    } else {
        printf("Map is full, cannot add more locations!\n");
    }
}

float calculateDistance(Location a, Location b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void findShortestPath(Map *map, Location start, Location end) {
    printf("Calculating shortest path from '%s' to '%s'\n", start.name, end.name);
    // For simplicity, the shortest path is only straight line distance in this simulation
    float distance = calculateDistance(start, end);
    printf("The distance from '%s' to '%s' is %.2f units.\n", start.name, end.name, distance);
}

void printLocations(Map *map) {
    for (int i = 0; i < map->size; i++) {
        printf("%s: (%.2f, %.2f)\n", map->points[i].name, map->points[i].x, map->points[i].y);
    }
}

void romanticEncounter(Location romeo, Location juliet) {
    printf("\nAt last, they meet in the moonlit night!\n");
    printf("Romeo, standing at (%f, %f), with a heart full of love,\n", romeo.x, romeo.y);
    printf("Juliet, radiant and blossoming, embraces him at (%f, %f).\n", juliet.x, juliet.y);
    printf("Ah, the sweet tragedy of love that unites and divides!\n");
}