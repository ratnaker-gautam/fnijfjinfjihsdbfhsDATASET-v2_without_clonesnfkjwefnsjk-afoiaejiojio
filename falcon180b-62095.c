//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LOCATIONS 5
#define MAX_DISTANCE 1000

struct location {
    char name[20];
    double latitude;
    double longitude;
};

void generate_random_location(struct location *location) {
    srand(time(NULL));
    location->latitude = rand() % 90 + 1;
    location->longitude = rand() % 180 + 1;
    sprintf(location->name, "Location %d", rand() % 1000);
}

int main() {
    struct location locations[NUM_LOCATIONS];
    int num_locations = 0;
    double user_latitude = 37.7749;
    double user_longitude = -122.4194;

    for (int i = 0; i < NUM_LOCATIONS; i++) {
        generate_random_location(&locations[i]);
        num_locations++;
    }

    printf("Welcome to the GPS Navigation System!\n");
    printf("You are currently at (%f, %f)\n", user_latitude, user_longitude);

    int destination_index;
    do {
        printf("Enter the index of your destination (1-%d): ", num_locations - 1);
        scanf("%d", &destination_index);
    } while (destination_index < 1 || destination_index > num_locations - 1);

    double destination_latitude = locations[destination_index].latitude;
    double destination_longitude = locations[destination_index].longitude;

    double distance = sqrt(pow(user_latitude - destination_latitude, 2) + pow(user_longitude - destination_longitude, 2));

    if (distance > MAX_DISTANCE) {
        printf("The destination is too far away.\n");
    } else {
        printf("The distance to your destination is %.2f units.\n", distance);
    }

    return 0;
}