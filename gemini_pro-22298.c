//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROAD_LENGTH 100
#define CAR_COUNT 10

typedef struct car {
    int position;
    int speed;
} Car;

void initialize_road(Car* cars) {
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 5 + 1;
    }
}

void update_road(Car* cars) {
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0;
        }
    }
}

void draw_road(Car* cars) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        bool car_present = false;
        for (int j = 0; j < CAR_COUNT; j++) {
            if (cars[j].position == i) {
                car_present = true;
                break;
            }
        }
        if (car_present) {
            printf("|C|");
        } else {
            printf("| |");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Car cars[CAR_COUNT];
    initialize_road(cars);

    for (int i = 0; i < 100; i++) {
        update_road(cars);
        draw_road(cars);
    }

    return 0;
}