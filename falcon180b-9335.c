//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 1000

int roads[MAX_ROADS];
int cars[MAX_ROADS];
int time_passed = 0;

void init() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = 0;
        cars[i] = 0;
    }
}

void generate_car(int road) {
    if (roads[road] < MAX_CARS) {
        roads[road]++;
        cars[road]++;
        printf("A car has entered road %d\n", road);
    } else {
        printf("Road %d is already full\n", road);
    }
}

void move_cars() {
    for (int i = 0; i < MAX_ROADS; i++) {
        if (cars[i] > 0) {
            cars[i]--;
            printf("A car has left road %d\n", i);
        }
    }
}

void print_status() {
    for (int i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: %d cars\n", i, cars[i]);
    }
}

int main() {
    srand(time(NULL));
    init();

    while (time_passed < MAX_TIME) {
        int road = rand() % MAX_ROADS;
        generate_car(road);
        move_cars();
        print_status();
        time_passed++;
        sleep(1);
    }

    return 0;
}