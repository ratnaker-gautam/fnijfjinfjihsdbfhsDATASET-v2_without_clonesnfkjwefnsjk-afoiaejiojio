//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define ROAD_LENGTH 100
#define CAR_LENGTH 10
#define SPEED_LIMIT 50
#define RED_LIGHT_TIME 30
#define GREEN_LIGHT_TIME 60

typedef struct {
    int id;
    int position;
    int speed;
    int direction;
} Car;

typedef struct {
    int id;
    int length;
    int green_light_time;
    int red_light_time;
} Road;

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    int num_roads = 0;
    int num_cars = 0;

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].length = ROAD_LENGTH;
        roads[i].green_light_time = GREEN_LIGHT_TIME;
        roads[i].red_light_time = RED_LIGHT_TIME;
        num_roads++;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = 0;
        cars[i].direction = 1;
        num_cars++;
    }

    int current_road = 0;
    int current_car = 0;

    while (1) {
        system("clear");

        printf("Current road: %d\n", current_road);
        printf("Current car: %d\n", current_car);

        for (int i = 0; i < num_roads; i++) {
            if (i == current_road) {
                printf("*");
            } else {
                printf("-");
            }
        }

        printf("\n");

        for (int i = 0; i < num_cars; i++) {
            if (i == current_car) {
                printf("C");
            } else {
                printf(".");
            }
        }

        printf("\n");

        if (current_road == num_roads - 1) {
            current_road = 0;
        } else {
            current_road++;
        }

        if (current_car == num_cars - 1) {
            current_car = 0;
        } else {
            current_car++;
        }

        usleep(100000);
    }

    return 0;
}