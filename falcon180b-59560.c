//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define MIN_DISTANCE 10
#define MAX_DISTANCE 2000

struct location {
    char name[50];
    int x;
    int y;
};

void generate_locations(struct location locations[], int num_locations) {
    srand(time(NULL));
    for (int i = 0; i < num_locations; i++) {
        locations[i].x = rand() % MAX_DISTANCE;
        locations[i].y = rand() % MAX_DISTANCE;
        sprintf(locations[i].name, "Location %d", i + 1);
    }
}

void print_map(struct location locations[], int num_locations) {
    printf("GPS Navigation Simulation\n");
    printf("-------------------------\n");
    for (int i = 0; i < num_locations; i++) {
        printf("Location %d: %s (%d, %d)\n", i + 1, locations[i].name, locations[i].x, locations[i].y);
    }
}

void find_nearest_location(struct location locations[], int num_locations, int x, int y) {
    int min_distance = MAX_DISTANCE;
    int nearest_index = -1;

    for (int i = 0; i < num_locations; i++) {
        int dx = abs(locations[i].x - x);
        int dy = abs(locations[i].y - y);
        int distance = dx + dy;

        if (distance < min_distance || i == 0) {
            min_distance = distance;
            nearest_index = i;
        }
    }

    if (nearest_index!= -1) {
        printf("The nearest location is: %s\n", locations[nearest_index].name);
    } else {
        printf("No locations found within %d meters.\n", MIN_DISTANCE);
    }
}

int main() {
    struct location locations[MAX_LOCATIONS];
    int num_locations = rand() % MAX_LOCATIONS + 1;

    generate_locations(locations, num_locations);
    print_map(locations, num_locations);

    int x = rand() % MAX_DISTANCE;
    int y = rand() % MAX_DISTANCE;

    find_nearest_location(locations, num_locations, x, y);

    return 0;
}