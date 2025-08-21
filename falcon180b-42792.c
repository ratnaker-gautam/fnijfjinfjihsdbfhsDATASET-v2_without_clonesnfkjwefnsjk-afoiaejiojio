//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point current;
    Point destination;
    int speed;
} GPS;

void initializeGPS(GPS* gps) {
    gps->current.x = rand() % 1000;
    gps->current.y = rand() % 1000;
    gps->destination.x = rand() % 1000;
    gps->destination.y = rand() % 1000;
    gps->speed = rand() % 10;
}

void moveGPS(GPS* gps) {
    double distance = sqrt(pow(gps->current.x - gps->destination.x, 2) + pow(gps->current.y - gps->destination.y, 2));
    double time = distance / gps->speed;
    double dx = (gps->destination.x - gps->current.x) / time;
    double dy = (gps->destination.y - gps->current.y) / time;
    gps->current.x += dx;
    gps->current.y += dy;
}

void printGPS(GPS* gps) {
    printf("Current position: (%lf, %lf)\n", gps->current.x, gps->current.y);
    printf("Destination: (%lf, %lf)\n", gps->destination.x, gps->destination.y);
    printf("Speed: %d\n", gps->speed);
}

int main() {
    srand(time(NULL));
    GPS gps;
    initializeGPS(&gps);
    int steps = 0;
    while (steps < 100) {
        moveGPS(&gps);
        printGPS(&gps);
        steps++;
        usleep(100000);
    }
    return 0;
}