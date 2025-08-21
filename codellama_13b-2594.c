//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_TRAFFIC_LIGHT_SEQUENCE 10

typedef struct {
    int id;
    int speed;
    int direction;
    int lane;
    int current_lane;
} car_t;

typedef struct {
    int sequence[MAX_TRAFFIC_LIGHT_SEQUENCE];
    int current_step;
} traffic_light_t;

void simulate_traffic_light(traffic_light_t* traffic_light, car_t* cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].direction == traffic_light->sequence[traffic_light->current_step]) {
            cars[i].current_lane = traffic_light->sequence[traffic_light->current_step];
        }
        if (cars[i].current_lane == traffic_light->sequence[traffic_light->current_step]) {
            cars[i].speed += 1;
        } else {
            cars[i].speed -= 1;
        }
    }
    traffic_light->current_step = (traffic_light->current_step + 1) % MAX_TRAFFIC_LIGHT_SEQUENCE;
}

void print_traffic_light(traffic_light_t* traffic_light) {
    printf("Traffic light sequence: ");
    for (int i = 0; i < MAX_TRAFFIC_LIGHT_SEQUENCE; i++) {
        printf("%d ", traffic_light->sequence[i]);
    }
    printf("\n");
}

void print_cars(car_t* cars, int num_cars) {
    printf("Cars: \n");
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d: Speed %d, Direction %d, Lane %d, Current Lane %d\n", cars[i].id, cars[i].speed, cars[i].direction, cars[i].lane, cars[i].current_lane);
    }
}

int main() {
    srand(time(NULL));

    car_t cars[MAX_CARS];
    traffic_light_t traffic_light;

    for (int i = 0; i < MAX_TRAFFIC_LIGHT_SEQUENCE; i++) {
        traffic_light.sequence[i] = i % 4;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].speed = 0;
        cars[i].direction = rand() % 4;
        cars[i].lane = rand() % 4;
        cars[i].current_lane = cars[i].lane;
    }

    for (int i = 0; i < 100; i++) {
        simulate_traffic_light(&traffic_light, cars, MAX_CARS);
        print_traffic_light(&traffic_light);
        print_cars(cars, MAX_CARS);
        printf("\n");
    }

    return 0;
}