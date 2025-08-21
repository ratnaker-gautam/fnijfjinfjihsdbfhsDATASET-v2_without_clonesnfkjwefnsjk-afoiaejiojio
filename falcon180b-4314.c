//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct point {
    double x;
    double y;
};

struct point get_destination(struct point current_location, double distance, double direction) {
    double dx = distance * cos(direction);
    double dy = distance * sin(direction);
    struct point destination;
    destination.x = current_location.x + dx;
    destination.y = current_location.y + dy;
    return destination;
}

double get_distance(struct point a, struct point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double get_direction(struct point a, struct point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    double direction = atan2(dy, dx);
    if (direction < 0) {
        direction += 2 * PI;
    }
    return direction;
}

void main() {
    struct point current_location;
    struct point destination;
    double distance;
    double direction;
    int choice;
    char input[20];

    printf("Enter your current location (x y): ");
    scanf("%lf %lf", &current_location.x, &current_location.y);

    printf("Enter your destination (x y): ");
    scanf("%s", input);
    sscanf(input, "%lf %lf", &destination.x, &destination.y);

    distance = get_distance(current_location, destination);
    direction = get_direction(current_location, destination);

    printf("Distance to destination: %.2lf km\n", distance);
    printf("Direction to destination: %.2lf degrees\n", direction);

    while (1) {
        printf("Enter your choice:\n1. Move forward\n2. Turn left\n3. Turn right\n4. Stop\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Moving forward...\n");
            break;
        case 2:
            printf("Turning left...\n");
            break;
        case 3:
            printf("Turning right...\n");
            break;
        case 4:
            printf("Stopping...\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}