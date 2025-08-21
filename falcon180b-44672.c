//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <semaphore.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_OF_ROADS 4
#define MAX_WAIT_TIME 5

sem_t road_semaphores[NUM_OF_ROADS];
sem_t pedestrian_semaphores[NUM_OF_ROADS];
int road_light_states[NUM_OF_ROADS];
int pedestrian_light_states[NUM_OF_ROADS];
int current_time = 0;
int time_to_change = 5;

void init_semaphores() {
    for (int i = 0; i < NUM_OF_ROADS; i++) {
        sem_init(&road_semaphores[i], 0, 1);
        sem_init(&pedestrian_semaphores[i], 0, 0);
    }
}

void set_road_light(int road_num, int light_state) {
    road_light_states[road_num] = light_state;
}

void set_pedestrian_light(int road_num, int light_state) {
    pedestrian_light_states[road_num] = light_state;
}

int get_road_light(int road_num) {
    return road_light_states[road_num];
}

int get_pedestrian_light(int road_num) {
    return pedestrian_light_states[road_num];
}

void change_lights() {
    for (int i = 0; i < NUM_OF_ROADS; i++) {
        if (road_light_states[i] == RED_LIGHT) {
            road_light_states[i] = GREEN_LIGHT;
            pedestrian_light_states[i] = RED_LIGHT;
        } else if (road_light_states[i] == GREEN_LIGHT) {
            road_light_states[i] = YELLOW_LIGHT;
            pedestrian_light_states[i] = RED_LIGHT;
        } else if (road_light_states[i] == YELLOW_LIGHT) {
            road_light_states[i] = RED_LIGHT;
            pedestrian_light_states[i] = GREEN_LIGHT;
        }
    }
    current_time++;
    if (current_time >= time_to_change) {
        current_time = 0;
    }
}

void cross_road(int road_num) {
    sem_wait(&pedestrian_semaphores[road_num]);
    printf("Pedestrian crossing road %d\n", road_num);
    sem_post(&pedestrian_semaphores[road_num]);
}

void pass_road(int road_num) {
    sem_wait(&road_semaphores[road_num]);
    printf("Vehicle passing road %d\n", road_num);
    sem_post(&road_semaphores[road_num]);
}

int main() {
    init_semaphores();
    while (1) {
        change_lights();
        sleep(1);
    }
    return 0;
}