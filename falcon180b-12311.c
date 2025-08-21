//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 60

struct road {
    int length;
    int cars;
};

struct car {
    int speed;
    int road;
    int start_time;
    int end_time;
};

int main() {
    srand(time(NULL));
    struct road roads[MAX_ROADS];
    struct car cars[MAX_CARS];
    int num_roads, num_cars;
    int i, j;

    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 101;
    }

    printf("Enter number of cars: ");
    scanf("%d", &num_cars);

    for (i = 0; i < num_cars; i++) {
        cars[i].speed = rand() % 11;
        cars[i].road = rand() % MAX_ROADS;
        cars[i].start_time = rand() % MAX_TIME;
        cars[i].end_time = cars[i].start_time + rand() % (MAX_TIME - cars[i].start_time);
    }

    printf("Enter number of roads: ");
    scanf("%d", &num_roads);

    for (i = 0; i < num_roads; i++) {
        printf("Road %d length: ", i);
        scanf("%d", &roads[i].length);
    }

    for (i = 0; i < MAX_TIME; i++) {
        for (j = 0; j < MAX_ROADS; j++) {
            int count = 0;
            int total_speed = 0;

            for (int k = 0; k < num_cars; k++) {
                if (cars[k].road == j && cars[k].start_time <= i && cars[k].end_time > i) {
                    count++;
                    total_speed += cars[k].speed;
                }
            }

            if (count > 0) {
                int avg_speed = total_speed / count;
                int num_passed = roads[j].length / avg_speed;

                if (num_passed > 0) {
                    for (int k = 0; k < count; k++) {
                        cars[k].start_time += num_passed;

                        if (cars[k].end_time <= i) {
                            cars[k].road = -1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}