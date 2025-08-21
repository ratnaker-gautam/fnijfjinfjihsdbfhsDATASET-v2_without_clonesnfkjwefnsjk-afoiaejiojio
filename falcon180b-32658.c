//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} Position;

Position get_position(Vector v, double radius) {
    Position p;
    p.latitude = atan2(v.y, v.x) * 180 / PI;
    p.longitude = atan2(v.z, sqrt(v.x * v.x + v.y * v.y)) * 180 / PI;
    p.altitude = v.z * radius;
    return p;
}

void print_position(Position p) {
    printf("Latitude: %.2f\nLongitude: %.2f\nAltitude: %.2f\n", p.latitude, p.longitude, p.altitude);
}

int main() {
    srand(time(NULL));
    double radius = 6371; // Earth's radius in kilometers
    Vector v;
    Position p;
    int choice;

    do {
        printf("Enter your choice:\n");
        printf("1. Enter position\n2. Generate random position\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter latitude and longitude (in degrees): ");
            scanf("%lf %lf", &v.x, &v.y);
            v.z = 0;
            p = get_position(v, radius);
            print_position(p);
            break;

        case 2:
            v.x = rand() % 180 - 90;
            v.y = rand() % 180 - 90;
            v.z = 0;
            p = get_position(v, radius);
            print_position(p);
            break;

        case 3:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}