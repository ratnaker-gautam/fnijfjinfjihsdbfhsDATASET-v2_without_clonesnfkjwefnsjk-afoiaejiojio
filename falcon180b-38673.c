//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 3

struct road {
    int cars;
    int wait_time;
    int capacity;
};

void init_road(struct road *road) {
    road->cars = 0;
    road->wait_time = 0;
    road->capacity = rand() % MAX_CARS + 1;
}

void add_car(struct road *road) {
    if (road->cars < road->capacity) {
        road->cars++;
    } else {
        printf("Road is full!\n");
    }
}

void remove_car(struct road *road) {
    if (road->cars > 0) {
        road->cars--;
    } else {
        printf("Road is empty!\n");
    }
}

void wait_car(struct road *road) {
    if (road->wait_time == MAX_WAIT_TIME) {
        printf("Car waited too long and left!\n");
        remove_car(road);
    } else {
        road->wait_time++;
    }
}

int main() {
    srand(time(NULL));

    struct road roads[MAX_ROADS];

    for (int i = 0; i < MAX_ROADS; i++) {
        init_road(&roads[i]);
    }

    int choice;
    while (1) {
        printf("\nTraffic Flow Simulation\n");
        printf("1. Add Car\n2. Remove Car\n3. Wait Car\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int road_num;
                printf("Enter road number: ");
                scanf("%d", &road_num);
                add_car(&roads[road_num]);
                break;
            case 2:
                road_num = rand() % MAX_ROADS;
                remove_car(&roads[road_num]);
                break;
            case 3:
                road_num = rand() % MAX_ROADS;
                wait_car(&roads[road_num]);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}