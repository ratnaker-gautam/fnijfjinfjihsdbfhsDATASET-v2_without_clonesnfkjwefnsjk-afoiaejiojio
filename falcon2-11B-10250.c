//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TURNS 10
#define MAX_DISTANCE 1000

typedef struct {
    int latitude;
    int longitude;
} Location;

typedef struct {
    int distance;
    int direction;
} Navigation;

int main() {
    Location current;
    Location destination;
    Navigation navigation;
    int turns = 0;

    // Generate random destination coordinates
    srand(time(NULL));
    destination.latitude = rand() % 1000 + 1;
    destination.longitude = rand() % 1000 + 1;

    // Prompt user for current location
    printf("Enter your current latitude and longitude (separated by a space): ");
    scanf("%d %d", &current.latitude, &current.longitude);

    // Calculate distance and direction between current location and destination
    navigation.distance = sqrt(pow(destination.latitude - current.latitude, 2) + pow(destination.longitude - current.longitude, 2));
    if (destination.latitude > current.latitude) {
        navigation.direction = 1;
    } else if (destination.latitude < current.latitude) {
        navigation.direction = -1;
    } else if (destination.longitude > current.longitude) {
        navigation.direction = 0;
    } else {
        navigation.direction = 2;
    }

    // Provide turn-by-turn navigation instructions
    printf("Distance to destination: %d km\n", navigation.distance);
    printf("Direction: %d km north/south, %d km east/west\n", navigation.direction, navigation.distance * navigation.direction);

    // Simulate turning
    while (turns < MAX_TURNS) {
        if (navigation.direction == 1) {
            printf("Turn right.\n");
        } else if (navigation.direction == -1) {
            printf("Turn left.\n");
        } else if (navigation.direction == 0) {
            printf("Continue straight.\n");
        } else {
            printf("Turn %d km north/south, %d km east/west.\n", navigation.direction, navigation.distance * navigation.direction);
        }

        turns++;
    }

    return 0;
}