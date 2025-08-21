//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100

typedef struct {
    int road;
    int car;
} Car;

Car cars[MAX_CARS];
int cars_count = 0;

int get_next_road(int car) {
    int i, j;
    for (i = 0; i < MAX_ROADS; i++) {
        for (j = 0; j < cars_count; j++) {
            if (cars[j].car == car) {
                if (cars[j].road == i) {
                    return i;
                }
            }
        }
    }
    return -1;
}

void add_car(int road, int car) {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].road == -1 || cars[i].car == -1) {
            cars[i].road = road;
            cars[i].car = car;
            return;
        }
    }
    printf("Error: Maximum number of cars reached\n");
}

int main() {
    int i, j, k;
    srand(time(NULL));

    for (i = 0; i < MAX_ROADS; i++) {
        for (j = 0; j < MAX_CARS; j++) {
            cars[j].road = -1;
            cars[j].car = -1;
        }
    }

    printf("Enter number of cars: ");
    int num_cars = 0;
    scanf("%d", &num_cars);

    for (j = 0; j < num_cars; j++) {
        printf("Enter road and car number: ");
        int road, car;
        scanf("%d%d", &road, &car);
        add_car(road, car);
    }

    for (i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: ", i);
        for (j = 0; j < MAX_CARS; j++) {
            if (cars[j].road == i) {
                printf("%d ", cars[j].car);
            }
        }
        printf("\n");
    }

    return 0;
}