//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_CARS 10
#define DELAY 2

int road_status[NUM_ROADS] = {0};
int car_status[NUM_CARS] = {0};
int car_road[NUM_CARS] = {0};

void *car_thread(void *param) {
    int id = *((int *) param);
    int road = 0;

    while(1) {
        if(road_status[road] == 0) {
            road_status[road] = 1;
            car_road[id] = road;
            printf("Car %d is on road %d\n", id, road);
            break;
        }
        road = (road + 1) % NUM_ROADS;
    }

    while(road_status[car_road[id]] == 1) {
        printf("Car %d is waiting on road %d\n", id, car_road[id]);
        sleep(DELAY);
    }

    road_status[car_road[id]] = 0;
    printf("Car %d has left road %d\n", id, car_road[id]);

    pthread_exit(0);
}

int main() {
    int i, j;
    pthread_t thread_id[NUM_CARS];

    srand(time(NULL));

    for(i = 0; i < NUM_ROADS; i++) {
        road_status[i] = 0;
    }

    for(i = 0; i < NUM_CARS; i++) {
        car_status[i] = 0;
        car_road[i] = -1;
    }

    for(i = 0; i < NUM_CARS; i++) {
        pthread_create(&thread_id[i], NULL, car_thread, (void *) &i);
        printf("Car %d is on the road\n", i);
        sleep(rand() % 5);
    }

    for(i = 0; i < NUM_CARS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}