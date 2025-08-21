//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_POINTS 100
#define MAX_TIME 1000

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
    int time;
} Route;

Route routes[MAX_POINTS];
int num_routes;

void init() {
    srand(time(NULL));
    num_routes = 0;
}

void generate_routes() {
    for (int i = 0; i < MAX_POINTS; i++) {
        routes[i].start.x = rand() % 100;
        routes[i].start.y = rand() % 100;
        routes[i].end.x = rand() % 100;
        routes[i].end.y = rand() % 100;
        routes[i].time = rand() % MAX_TIME + 1;
    }
}

void display_routes() {
    for (int i = 0; i < num_routes; i++) {
        printf("Route %d: (%d,%d) -> (%d,%d) in %d seconds\n", i+1, routes[i].start.x, routes[i].start.y, routes[i].end.x, routes[i].end.y, routes[i].time);
    }
}

int main() {
    init();
    generate_routes();
    display_routes();
    return 0;
}