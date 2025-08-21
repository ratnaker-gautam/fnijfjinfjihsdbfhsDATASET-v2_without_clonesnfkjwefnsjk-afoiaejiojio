//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_CARS 10
#define MAX_ROAD 100
#define RED_LIGHT 0
#define GREEN_LIGHT 1

int road[MAX_ROAD];
int car_num = 0;
int car_speed[MAX_CARS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
int car_pos[MAX_CARS] = {0};
int car_wait[MAX_CARS] = {0};
int car_dir[MAX_CARS] = {1};
int light_state = RED_LIGHT;

void *car_thread(void *arg) {
    int i = *(int *)arg;
    int distance = 0;

    while (1) {
        if (car_wait[i] == 0) {
            if (car_dir[i] == 1) {
                if (car_pos[i] < MAX_ROAD - 1 && road[car_pos[i] + 1] == GREEN_LIGHT) {
                    road[car_pos[i] + 1] = RED_LIGHT;
                    car_pos[i]++;
                    car_wait[i] = car_speed[i];
                } else {
                    car_wait[i] = car_speed[i];
                }
            } else {
                if (car_pos[i] > 0 && road[car_pos[i] - 1] == GREEN_LIGHT) {
                    road[car_pos[i] - 1] = RED_LIGHT;
                    car_pos[i]--;
                    car_wait[i] = car_speed[i];
                } else {
                    car_wait[i] = car_speed[i];
                }
            }
        } else {
            car_wait[i]--;
        }

        if (car_wait[i] == 0) {
            if (car_dir[i] == 1) {
                road[car_pos[i]] = GREEN_LIGHT;
                car_pos[i]++;
            } else {
                road[car_pos[i]] = GREEN_LIGHT;
                car_pos[i]--;
            }
        }

        distance = car_pos[i] * car_speed[i];
        printf("Car %d is at position %d (%d meters from start)\n", i, car_pos[i], distance);
        sleep(1);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t thread_id[MAX_CARS];

    for (i = 0; i < MAX_CARS; i++) {
        pthread_create(&thread_id[i], NULL, car_thread, (void *)&i);
    }

    while (1) {
        printf("Press 1 to change the light to green, 0 to change the light to red\n");
        scanf("%d", &light_state);

        if (light_state == GREEN_LIGHT) {
            road[0] = GREEN_LIGHT;
        } else {
            road[0] = RED_LIGHT;
        }

        sleep(1);
    }

    return 0;
}