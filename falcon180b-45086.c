//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 100

typedef struct {
    int id;
    int road;
    int speed;
    int start_time;
    int end_time;
} Car;

int roads[MAX_ROADS];
Car cars[MAX_CARS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = rand() % 10 + 1;
    }
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].road = rand() % MAX_ROADS;
        cars[i].speed = rand() % 6 + 1;
        cars[i].start_time = rand() % MAX_TIME + 1;
        cars[i].end_time = cars[i].start_time + rand() % 10 + 1;
    }
}

void print_road(int road) {
    printf("Road %d: ", road);
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].road == road && cars[i].start_time <= MAX_TIME && cars[i].end_time >= MAX_TIME) {
            printf("%d ", cars[i].id);
        }
    }
    printf("\n");
}

int main() {
    init();
    int current_time = 1;
    while (current_time <= MAX_TIME) {
        for (int i = 0; i < MAX_ROADS; i++) {
            printf("Road %d: ", i);
            for (int j = 0; j < MAX_CARS; j++) {
                if (cars[j].road == i && cars[j].start_time <= current_time && cars[j].end_time >= current_time) {
                    printf("%d ", cars[j].id);
                }
            }
            printf("\n");
        }
        printf("\n");
        current_time++;
    }
    return 0;
}