//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100

typedef struct {
    int x, y;
} Car;

int main(int argc, char *argv[]) {
    int i, j, n, m, k, l;
    srand(time(0));

    Car cars[MAX_CARS];
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].x = (rand() % 100) - 50;
        cars[i].y = (rand() % 100) - 50;
    }

    n = 0;
    m = 0;
    k = 0;
    l = 0;
    int start_x = 0, start_y = 0, end_x = 0, end_y = 0;

    while (n < MAX_CARS) {
        int min_distance = 1000000;
        int car_index = 0;
        for (i = 0; i < MAX_CARS; i++) {
            if (n == i) continue;
            int distance = (cars[i].x - cars[n].x) * (cars[i].x - cars[n].x) + (cars[i].y - cars[n].y) * (cars[i].y - cars[n].y);
            if (distance < min_distance) {
                min_distance = distance;
                car_index = i;
            }
        }

        if (start_x == end_x && start_y == end_y) {
            k++;
        } else {
            start_x = cars[n].x;
            start_y = cars[n].y;
            m++;
            end_x = cars[car_index].x;
            end_y = cars[car_index].y;
            l++;
        }

        n++;
    }

    printf("Number of collisions: %d\n", k);
    printf("Number of turns: %d\n", l);
    printf("Number of cars: %d\n", m);
    printf("Number of cars that crashed: %d\n", n - m);
    printf("End of simulation.\n");

    return 0;
}