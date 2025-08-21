//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LANE_NUM 4
#define CAR_NUM 100
#define SPEED_LIMIT 10
#define TIME_INTERVAL 100

typedef struct {
    int id;
    int speed;
    int lane;
    int position;
    int destination;
} Car;

void init_cars(Car cars[]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < CAR_NUM; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % SPEED_LIMIT + 1;
        cars[i].lane = rand() % LANE_NUM;
        cars[i].position = 0;
        cars[i].destination = rand() % 100;
    }
}

void move_car(Car* car) {
    if (car->position < car->destination) {
        car->position++;
    } else {
        car->speed = 0;
    }
}

void print_cars(Car cars[]) {
    int i;
    for (i = 0; i < CAR_NUM; i++) {
        printf("Car %d: ", cars[i].id);
        if (cars[i].speed > 0) {
            printf("Moving at %d km/h\n", cars[i].speed);
        } else {
            printf("Stopped\n");
        }
    }
}

void simulate_traffic(Car cars[]) {
    int i;
    while (1) {
        move_car(cars);
        print_cars(cars);
        sleep(TIME_INTERVAL);
    }
}

int main() {
    Car cars[CAR_NUM];
    init_cars(cars);
    int i;
    for (i = 0; i < LANE_NUM; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void*)simulate_traffic, (void*)&cars[i*CAR_NUM/LANE_NUM]);
    }
    return 0;
}