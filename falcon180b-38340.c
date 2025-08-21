//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Point {
    double x;
    double y;
    double z;
};

struct Point GPS_read() {
    struct Point point;
    printf("Enter GPS coordinates (x y z): ");
    scanf("%lf %lf %lf", &point.x, &point.y, &point.z);
    return point;
}

void GPS_display(struct Point point) {
    printf("GPS Coordinates: (%lf, %lf, %lf)\n", point.x, point.y, point.z);
}

double distance(struct Point p1, struct Point p2) {
    double d = sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2) + pow(p2.z - p1.z, 2));
    return d;
}

int main() {
    struct Point point1, point2;
    int choice;
    do {
        printf("GPS Navigation Simulation\n");
        printf("1. Enter GPS coordinates\n");
        printf("2. Calculate distance between two points\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                point1 = GPS_read();
                GPS_display(point1);
                break;
            case 2:
                point1 = GPS_read();
                point2 = GPS_read();
                printf("Distance between two points: %lf\n", distance(point1, point2));
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice!= 3);
    return 0;
}