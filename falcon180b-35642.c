//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 50
#define MAX_LANES 3
#define MIN_SPEED 10
#define MAX_SPEED 100

typedef struct {
    int speed;
    int position;
} Car;

typedef struct {
    int lanes;
    int capacity;
} Road;

Road roads[MAX_ROADS];
Car cars[MAX_CARS];

void initialize() {
    int i, j;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].lanes = rand() % MAX_LANES + 1;
        roads[i].capacity = (roads[i].lanes * 100) / (MIN_SPEED + MAX_SPEED);
    }
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].position = 0;
    }
}

void print_road(int road_index) {
    int i, j;
    printf("Road %d:\n", road_index);
    for (i = 0; i < roads[road_index].lanes; i++) {
        for (j = 0; j < cars[0].speed; j++) {
            if (cars[i].position + j >= roads[road_index].capacity) {
                break;
            }
            printf(" ");
        }
        printf("C");
    }
    printf("\n");
}

void move_cars() {
    int i, j;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].position < roads[0].capacity) {
            for (j = 0; j < cars[0].speed; j++) {
                if (cars[i].position + j >= roads[0].capacity) {
                    break;
                }
                if (roads[0].lanes > 1) {
                    int k = 0;
                    while (k < roads[0].lanes &&
                           (cars[i].position + j + k * cars[i].speed >= roads[0].capacity ||
                            cars[k].position + j + i * cars[k].speed >= roads[0].capacity)) {
                        k++;
                    }
                    if (k < roads[0].lanes) {
                        cars[i].position += cars[k].speed;
                        cars[k].position -= cars[i].speed;
                    }
                } else {
                    cars[i].position += cars[0].speed;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initialize();
    while (1) {
        system("clear");
        int i;
        for (i = 0; i < MAX_ROADS; i++) {
            print_road(i);
        }
        move_cars();
        usleep(100000);
    }
    return 0;
}