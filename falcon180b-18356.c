//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define WAIT_TIME 2

struct road {
    int speed;
    int num_cars;
    int wait_time;
};

void init_roads(struct road* roads) {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        roads[i].num_cars = 0;
        roads[i].wait_time = WAIT_TIME;
    }
}

void add_car(struct road* roads, int road_num) {
    roads[road_num].num_cars++;
}

void remove_car(struct road* roads, int road_num) {
    roads[road_num].num_cars--;
}

void move_cars(struct road* roads) {
    for (int i = 0; i < NUM_ROADS; i++) {
        if (roads[i].num_cars > 0) {
            for (int j = 0; j < roads[i].num_cars; j++) {
                if (roads[i].speed >= MAX_SPEED) {
                    printf("Road %d is congested.\n", i);
                } else {
                    roads[i].speed += 1;
                }
            }
        } else {
            roads[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        }
    }
}

int main() {
    srand(time(NULL));
    struct road roads[NUM_ROADS];
    init_roads(roads);

    int choice;
    while (1) {
        printf("\nTraffic Flow Simulation\n");
        printf("1. Add a car\n");
        printf("2. Remove a car\n");
        printf("3. Move cars\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the road number: ");
                int road_num;
                scanf("%d", &road_num);
                add_car(roads, road_num);
                break;
            case 2:
                printf("Enter the road number: ");
                road_num = rand() % NUM_ROADS;
                remove_car(roads, road_num);
                break;
            case 3:
                move_cars(roads);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}