//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define RED_LIGHT_TIME 5
#define YELLOW_LIGHT_TIME 3
#define GREEN_LIGHT_TIME 10
#define COUNTDOWN_TIME 1

typedef struct {
    int id;
    int direction;
    int speed;
    int position;
} Car;

void init_cars(Car* cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].direction = 1;
        cars[i].speed = rand() % 6 + 1;
        cars[i].position = rand() % (RED_LIGHT_TIME + YELLOW_LIGHT_TIME + GREEN_LIGHT_TIME);
    }
}

void update_cars(Car* cars, int light, int time) {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].position < light) {
            cars[i].position += time;
        }
    }
}

void print_cars(Car* cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("%d: %d %d %d\n", i + 1, cars[i].direction, cars[i].speed, cars[i].position);
    }
}

int main() {
    srand(time(NULL));
    Car cars[MAX_CARS];
    init_cars(cars);

    int light = RED_LIGHT_TIME;
    while (1) {
        printf("Light: %d\n", light);
        print_cars(cars);
        update_cars(cars, light, COUNTDOWN_TIME);
        if (light == RED_LIGHT_TIME) {
            light = YELLOW_LIGHT_TIME;
        } else if (light == YELLOW_LIGHT_TIME) {
            light = GREEN_LIGHT_TIME;
        } else {
            light = RED_LIGHT_TIME;
        }
        sleep(1);
    }

    return 0;
}