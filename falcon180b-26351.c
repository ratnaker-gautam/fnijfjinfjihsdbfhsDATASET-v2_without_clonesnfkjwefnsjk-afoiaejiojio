//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LAT_RANGE 90
#define LNG_RANGE 180

typedef struct {
    double lat;
    double lng;
} location;

void init_location(location *loc) {
    loc->lat = rand() % LAT_RANGE - LAT_RANGE / 2;
    loc->lng = rand() % LNG_RANGE - LNG_RANGE / 2;
}

void print_location(location loc) {
    printf("Latitude: %.2f\nLongitude: %.2f\n", loc.lat, loc.lng);
}

int main() {
    srand(time(NULL));

    location current_loc, destination_loc;
    int choice;

    init_location(&current_loc);
    init_location(&destination_loc);

    printf("Welcome to GPS Navigation Simulation\n");
    printf("Current location: ");
    print_location(current_loc);
    printf("Destination: ");
    print_location(destination_loc);

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Set new destination\n");
        printf("2. Get directions\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                init_location(&destination_loc);
                printf("New destination set.\n");
                break;
            case 2:
                double distance = sqrt(pow(destination_loc.lat - current_loc.lat, 2) + pow(destination_loc.lng - current_loc.lng, 2));
                printf("Distance to destination: %.2f\n", distance);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}