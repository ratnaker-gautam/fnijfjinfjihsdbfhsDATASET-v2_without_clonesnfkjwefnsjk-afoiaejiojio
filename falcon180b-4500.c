//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_ROAD_LENGTH 1000
#define MAX_CARS 1000
#define MAX_WAIT_TIME 10

typedef struct {
    int length;
    int cars;
    int wait_time;
} Road;

int main() {
    srand(time(NULL));
    int num_roads = rand() % MAX_ROADS + 1;
    Road roads[MAX_ROADS];

    for (int i = 0; i < num_roads; i++) {
        roads[i].length = rand() % MAX_ROAD_LENGTH + 1;
        roads[i].cars = 0;
        roads[i].wait_time = rand() % MAX_WAIT_TIME + 1;
    }

    int num_cars = rand() % MAX_CARS + 1;
    int car_speed = rand() % 101;

    printf("Simulating traffic flow on %d roads...\n", num_roads);

    while (1) {
        system("clear");
        for (int i = 0; i < num_roads; i++) {
            printf("Road %d: Length %d, Cars %d, Wait Time %d\n", i+1, roads[i].length, roads[i].cars, roads[i].wait_time);
        }

        int car_count = 0;
        for (int i = 0; i < num_roads; i++) {
            car_count += roads[i].cars;
        }

        printf("\nTotal Cars: %d\n", car_count);

        for (int i = 0; i < num_roads; i++) {
            if (roads[i].cars > 0) {
                printf("Cars on Road %d moving...\n", i+1);
                roads[i].cars--;
            }
        }

        for (int i = 0; i < num_roads; i++) {
            if (roads[i].cars == 0 && car_count > 0) {
                int new_car = rand() % car_speed + 1;
                printf("New car added to Road %d with speed %d\n", i+1, new_car);
                roads[i].cars = new_car;
                car_count--;
            }
        }

        if (car_count == 0) {
            printf("\nAll cars have reached their destinations.\n");
            break;
        }

        sleep(1);
    }

    return 0;
}