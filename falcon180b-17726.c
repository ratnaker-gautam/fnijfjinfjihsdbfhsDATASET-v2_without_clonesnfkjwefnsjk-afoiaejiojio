//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define TOTAL_CYCLES 10
#define RED_TIME 3
#define YELLOW_TIME 2
#define GREEN_TIME 5

int current_state = RED; // Initialize to red
int cycle_count = 0; // Initialize to 0

void *traffic_controller(void *arg) {
    while (1) {
        switch (current_state) {
            case RED:
                printf("RED light on\n");
                fflush(stdout);
                sleep(RED_TIME); // Sleep for 3 seconds
                current_state = YELLOW; // Change to yellow
                break;
            case YELLOW:
                printf("YELLOW light on\n");
                fflush(stdout);
                sleep(YELLOW_TIME); // Sleep for 2 seconds
                current_state = GREEN; // Change to green
                break;
            case GREEN:
                printf("GREEN light on\n");
                fflush(stdout);
                sleep(GREEN_TIME); // Sleep for 5 seconds
                current_state = RED; // Change to red
                break;
        }
        cycle_count++;
        if (cycle_count == TOTAL_CYCLES) {
            printf("Traffic light controller has completed %d cycles\n", TOTAL_CYCLES);
            exit(0);
        }
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int ret = pthread_create(&thread_id, NULL, traffic_controller, NULL);
    if (ret!= 0) {
        printf("Error: Unable to create thread, %d\n", ret);
        exit(-1);
    }
    printf("Traffic light controller started\n");
    return 0;
}