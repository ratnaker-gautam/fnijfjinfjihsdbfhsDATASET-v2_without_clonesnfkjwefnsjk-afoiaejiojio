//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>

#define CAR_COUNT 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 30
#define MIN_SPEED 5
#define SAFE_DISTANCE 20

typedef struct car_s {
    int id;
    int position;
    int speed;
} car_t;

typedef struct road_s {
    int length;
    car_t cars[CAR_COUNT];
    int car_count;
} road_t;

void init_road(road_t *road) {
    road->length = ROAD_LENGTH;
    road->car_count = 0;
    for (int i = 0; i < CAR_COUNT; i++) {
        road->cars[i].id = i;
        road->cars[i].position = rand() % ROAD_LENGTH;
        road->cars[i].speed = MIN_SPEED + rand() % (MAX_SPEED - MIN_SPEED);
    }
}

void update_road(road_t *road) {
    for (int i = 0; i < road->car_count; i++) {
        car_t *car = &road->cars[i];
        car->position += car->speed;
        if (car->position >= road->length) {
            car->position -= road->length;
        }
        int safe_distance = SAFE_DISTANCE;
        for (int j = i + 1; j < road->car_count; j++) {
            car_t *other_car = &road->cars[j];
            if (other_car->position - car->position < safe_distance) {
                safe_distance = other_car->position - car->position;
            }
        }
        car->speed = MIN_SPEED + rand() % (MAX_SPEED - MIN_SPEED);
        if (safe_distance < car->speed) {
            car->speed = safe_distance;
        }
    }
}

void print_road(road_t *road) {
    for (int i = 0; i < road->car_count; i++) {
        car_t *car = &road->cars[i];
        printf("Car %d: position %d, speed %d\n", car->id, car->position, car->speed);
    }
}

int main() {
    road_t road;
    init_road(&road);
    for (int i = 0; i < 100; i++) {
        update_road(&road);
        print_road(&road);
    }
    return 0;
}