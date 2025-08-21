//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

struct location {
    double latitude;
    double longitude;
};

struct route {
    struct location start;
    struct location end;
};

void get_random_location(struct location *loc) {
    loc->latitude = rand() % 90 - 45;
    loc->longitude = rand() % 180 - 90;
}

double distance(struct location a, struct location b) {
    double dlat = a.latitude - b.latitude;
    double dlon = a.longitude - b.longitude;
    return sqrt(pow(dlat, 2) + pow(dlon, 2));
}

void get_random_route(struct route *route) {
    get_random_location(&route->start);
    get_random_location(&route->end);
}

int main() {
    srand(time(NULL));

    struct location current_location;
    struct route current_route;

    get_random_location(&current_location);
    printf("You are currently at (%f, %f)\n", current_location.latitude, current_location.longitude);

    int choice;
    do {
        printf("What would you like to do?\n");
        printf("1. Get directions\n");
        printf("2. Get distance to destination\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                get_random_route(&current_route);
                printf("To get to (%f, %f), follow these directions:\n", current_route.end.latitude, current_route.end.longitude);
                break;
            case 2:
                printf("The distance to your destination is %.2f miles.\n", distance(current_location, current_route.end));
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}