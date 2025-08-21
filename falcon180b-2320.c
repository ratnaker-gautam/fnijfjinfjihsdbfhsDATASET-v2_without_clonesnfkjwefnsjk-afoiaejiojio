//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
// Traffic Flow Simulation

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 10

struct road {
    int length;
    int num_cars;
    int wait_time;
};

void init_roads(struct road *roads) {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].num_cars = 0;
        roads[i].wait_time = 0;
    }
}

void add_car(struct road *roads, int road_num) {
    roads[road_num].num_cars++;
}

void move_cars(struct road *roads, int road_num) {
    int i;
    for (i = 0; i < roads[road_num].num_cars; i++) {
        if (roads[road_num].wait_time >= MAX_WAIT_TIME) {
            printf("Car %d leaves road %d\n", i + 1, road_num + 1);
            roads[road_num].num_cars--;
        } else {
            printf("Car %d waits on road %d\n", i + 1, road_num + 1);
            roads[road_num].wait_time++;
        }
    }
}

int main() {
    srand(time(NULL));
    struct road roads[MAX_ROADS];
    init_roads(roads);

    int choice;
    while (1) {
        printf("\nTraffic Flow Simulation\n");
        printf("1. Add car\n");
        printf("2. Move cars\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter road number: ");
                int road_num;
                scanf("%d", &road_num);
                add_car(roads, road_num);
                break;
            case 2:
                printf("Enter road number: ");
                scanf("%d", &road_num);
                move_cars(roads, road_num);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}