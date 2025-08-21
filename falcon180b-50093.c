//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3

int state = RED;
int duration = 0;

void traffic_light() {
    while(1) {
        switch(state) {
            case RED:
                printf("Traffic light is red\n");
                duration = rand() % 5 + 1; // Random duration between 1 and 5 seconds
                state = GREEN;
                break;
            case YELLOW:
                printf("Traffic light is yellow\n");
                duration = 1; // Fixed duration of 1 second
                state = RED;
                break;
            case GREEN:
                printf("Traffic light is green\n");
                duration = rand() % 5 + 1; // Random duration between 1 and 5 seconds
                state = YELLOW;
                break;
            case PEDESTRIAN:
                printf("Pedestrian crossing\n");
                duration = rand() % 10 + 1; // Random duration between 1 and 10 seconds
                state = RED;
                break;
        }
        sleep(duration);
    }
}

int main() {
    srand(time(NULL));
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, (void*)traffic_light, NULL);
    while(1) {
        printf("Current state: %d\n", state);
        sleep(1);
    }
    return 0;
}