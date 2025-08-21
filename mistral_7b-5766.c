//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 3
#define NUM_CARS 10
#define LENGTH_OF_ROAD 50
#define MIN_SPEED 5
#define MAX_SPEED 30

typedef struct {
    int id;
    int position;
    int speed;
} Car;

typedef struct {
    Car cars[NUM_CARS];
    int free_spaces;
} Road;

Road roads[NUM_ROADS];

void print_roads() {
    int i, j;
    printf("*****************************************************\n");
    for (i = 0; i < NUM_ROADS; i++) {
        printf("ROAD %d: ", i + 1);
        for (j = 0; j < LENGTH_OF_ROAD; j++) {
            if (roads[i].free_spaces > j) {
                if (roads[i].cars[j].id != 0) {
                    printf("C%d  ", roads[i].cars[j].id);
                } else {
                    printf("   ");
                }
            } else {
                printf(" X ");
            }
        }
        printf("\n");
    }
    printf("*****************************************************\n");
}

void move_cars(Road *road) {
    int i;
    for (i = 0; i < road->free_spaces; i++) {
        if (road->cars[i].id != 0) {
            road->cars[i].position += road->cars[i].speed;
            if (road->cars[i].position >= LENGTH_OF_ROAD) {
                road->cars[i].position = 0;
                road->free_spaces++;
                road->cars[i].id = 0;
            }
        }
    }
}

void add_car_to_road(int road_number, int car_id) {
    int i;
    Road *road = &roads[road_number - 1];
    for (i = 0; i < road->free_spaces; i++) {
        if (road->cars[i].id == 0) {
            road->cars[i].id = car_id;
            road->cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
            road->free_spaces--;
            break;
        }
    }
}

int main() {
    int i, j, seed;
    srand(time(NULL));
    seed = time(NULL);

    for (i = 0; i < NUM_ROADS; i++) {
        roads[i].free_spaces = LENGTH_OF_ROAD;
        for (j = 0; j < NUM_CARS; j++) {
            add_car_to_road(i + 1, j + 1);
        }
    }

    while (1) {
        print_roads();
        for (i = 0; i < NUM_ROADS; i++) {
            move_cars(&roads[i]);
        }
        sleep(1);
    }

    return 0;
}