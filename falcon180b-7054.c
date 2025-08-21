//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_DELAY 5
#define MIN_DELAY 1
#define ROAD_LENGTH 100

typedef struct {
    int id;
    int position;
    int speed;
    int delay;
} Car;

Car cars[NUM_CARS];
int road_lengths[NUM_ROADS];
int road_occupancies[NUM_ROADS];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROADS; i++) {
        road_lengths[i] = ROAD_LENGTH;
        road_occupancies[i] = 0;
    }
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].delay = rand() % (MAX_DELAY - MIN_DELAY + 1) + MIN_DELAY;
    }
}

void update_car_positions() {
    for (int i = 0; i < NUM_CARS; i++) {
        int road_id = cars[i].position / ROAD_LENGTH;
        int position_on_road = cars[i].position % ROAD_LENGTH;
        if (road_occupancies[road_id] + 1 > road_lengths[road_id]) {
            cars[i].position -= ROAD_LENGTH;
            road_occupancies[road_id]--;
        } else {
            road_occupancies[road_id]++;
            cars[i].position += cars[i].speed;
        }
    }
}

void print_road_occupancies() {
    for (int i = 0; i < NUM_ROADS; i++) {
        printf("%d: %d\n", i, road_occupancies[i]);
    }
}

int main() {
    initialize();
    while (1) {
        update_car_positions();
        print_road_occupancies();
        sleep(1);
    }
    return 0;
}