//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINES 50
#define MAX_WORDS 10

typedef struct {
    char* name;
    char* coordinates;
    int* accuracy;
    int length;
} Location;

Location* createLocation(char* name, char* coordinates, int accuracy) {
    Location* location = (Location*)malloc(sizeof(Location));
    if (!location) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }
    location->name = strdup(name);
    location->coordinates = strdup(coordinates);
    location->accuracy = (int*)malloc(sizeof(int));
    if (!location->accuracy) {
        fprintf(stderr, "Memory allocation failed\n");
        free(location->name);
        free(location->coordinates);
        free(location);
        return NULL;
    }
    *location->accuracy = accuracy;
    location->length = strlen(coordinates);
    return location;
}

void freeLocation(Location* location) {
    free(location->name);
    free(location->coordinates);
    free(location->accuracy);
    free(location);
}

int main() {
    Location* location1 = createLocation("The Castle of Camelot", "42.56N, 71.12W", 100);
    if (!location1) {
        return 1;
    }
    printf("The Castle of Camelot - %s\n", location1->coordinates);
    printf("Location accuracy: %d\n", location1->accuracy[0]);
    freeLocation(location1);
    Location* location2 = createLocation("The Forest of Avelorn", "50.23N, 6.56E", 200);
    if (!location2) {
        return 1;
    }
    printf("The Forest of Avelorn - %s\n", location2->coordinates);
    printf("Location accuracy: %d\n", location2->accuracy[0]);
    freeLocation(location2);
    return 0;
}