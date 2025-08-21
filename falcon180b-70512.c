//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ROADS 10
#define MAX_CARS 50

typedef struct {
    int x,y;
} Point;

typedef struct {
    Point start, end;
    int speed;
    int direction;
} Car;

Car cars[MAX_CARS];
int num_cars;

int roads[MAX_ROADS][2];
int num_roads;

void init() {
    srand(time(NULL));
    num_cars = rand() % MAX_CARS + 1;
    num_roads = rand() % MAX_ROADS + 1;

    for(int i=0;i<num_cars;i++) {
        cars[i].start.x = rand() % 10;
        cars[i].start.y = rand() % 10;
        cars[i].end.x = rand() % 10;
        cars[i].end.y = rand() % 10;
        cars[i].speed = rand() % 10 + 1;
        cars[i].direction = rand() % 2;
    }

    for(int i=0;i<num_roads;i++) {
        roads[i][0] = rand() % 10;
        roads[i][1] = rand() % 10;
    }
}

void print_car(Car c) {
    if(c.direction == 0) {
        printf("\\");
    } else {
        printf("/");
    }
}

void print_road(int r) {
    int x1 = roads[r][0];
    int y1 = roads[r][1];
    printf("+---");
    for(int i=0;i<10;i++) {
        if(i == x1) {
            printf("\\");
        } else if(i == y1) {
            printf("/");
        } else {
            printf("-");
        }
    }
    printf("+\n");
}

int main() {
    init();
    printf("Cars:\n");
    for(int i=0;i<num_cars;i++) {
        printf("Car %d: ",i+1);
        print_car(cars[i]);
        printf("Speed: %d\n",cars[i].speed);
    }

    printf("\nRoads:\n");
    for(int i=0;i<num_roads;i++) {
        printf("Road %d: ",i+1);
        print_road(i);
    }

    return 0;
}