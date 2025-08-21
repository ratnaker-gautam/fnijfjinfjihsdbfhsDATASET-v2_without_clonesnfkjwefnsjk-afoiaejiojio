//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROAD 10
#define MAX_CAR 50
#define MAX_WAIT 10

struct car {
    int id;
    int speed;
    int position;
    int wait;
};

void init(struct car road[]) {
    int i;
    for (i = 0; i < MAX_ROAD; i++) {
        road[i].id = -1;
        road[i].speed = 0;
        road[i].position = 0;
        road[i].wait = 0;
    }
}

void add_car(struct car road[], int id, int speed) {
    int i;
    for (i = 0; i < MAX_ROAD; i++) {
        if (road[i].id == -1) {
            road[i].id = id;
            road[i].speed = speed;
            road[i].position = 0;
            road[i].wait = 0;
            return;
        }
    }
}

void move_car(struct car road[], int id) {
    int i;
    for (i = 0; i < MAX_ROAD; i++) {
        if (road[i].id == id) {
            if (road[i].wait > 0) {
                road[i].wait--;
            } else if (road[i].position < MAX_ROAD - 1) {
                road[i].position++;
            }
        }
    }
}

void print_road(struct car road[]) {
    int i;
    for (i = 0; i < MAX_ROAD; i++) {
        if (road[i].id!= -1) {
            printf("Car %d is at position %d with speed %d and waiting for %d seconds.\n", road[i].id, road[i].position, road[i].speed, road[i].wait);
        }
    }
}

int main() {
    struct car road[MAX_ROAD];
    init(road);

    int i;
    for (i = 0; i < MAX_CAR; i++) {
        add_car(road, i, rand() % 6 + 1);
    }

    int j;
    for (j = 0; j < MAX_WAIT; j++) {
        int id = rand() % MAX_CAR;
        int wait = rand() % 6;
        add_car(road, id, 0);
        road[id].wait = wait;
        printf("Car %d is waiting for %d seconds.\n", id, wait);
    }

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        print_road(road);
        sleep(1);
    }

    return 0;
}