//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_CARS 100
#define NUM_INTERSECTIONS 3
#define MAX_WAIT_TIME 10

typedef struct {
    int road;
    int direction;
    int speed;
    int wait_time;
} Car;

Car cars[NUM_CARS];
int road_status[NUM_ROADS];

void init_cars() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].road = rand() % NUM_ROADS;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 101;
        cars[i].wait_time = 0;
    }
}

void print_car(int index) {
    printf("Car %d is on road %d going %s at %d mph and waiting for %d seconds.\n",
           index, cars[index].road, cars[index].direction == 0? "left" : "right",
           cars[index].speed, cars[index].wait_time);
}

void move_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].wait_time > 0) {
            cars[i].wait_time--;
        } else {
            int speed = cars[i].speed;
            int direction = cars[i].direction;
            if (road_status[cars[i].road] == 0) {
                road_status[cars[i].road] = 1;
            } else if (road_status[cars[i].road] == 1 && direction == 0) {
                road_status[cars[i].road] = 2;
            } else if (road_status[cars[i].road] == 1 && direction == 1) {
                road_status[cars[i].road] = 3;
            }
            if (road_status[cars[i].road] == 2) {
                speed = 0;
            } else if (road_status[cars[i].road] == 3) {
                speed = 0;
            }
            cars[i].wait_time = MAX_WAIT_TIME;
            cars[i].speed = speed;
        }
    }
}

void change_road_status(int road, int status) {
    road_status[road] = status;
}

int main() {
    int i;
    init_cars();
    while (1) {
        system("clear");
        printf("Current traffic flow:\n");
        for (i = 0; i < NUM_CARS; i++) {
            print_car(i);
        }
        move_cars();
        usleep(100000);
    }
    return 0;
}