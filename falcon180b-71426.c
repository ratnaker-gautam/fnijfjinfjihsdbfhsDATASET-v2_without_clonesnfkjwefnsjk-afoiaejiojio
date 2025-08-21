//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT_DURATION 10 // 10 seconds
#define YELLOW_LIGHT_DURATION 3 // 3 seconds
#define GREEN_LIGHT_DURATION 20 // 20 seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

enum traffic_light_state {
    RED,
    YELLOW,
    GREEN
};

void *traffic_light_controller(void *arg) {
    enum traffic_light_state current_state = RED;
    enum traffic_light_state next_state = GREEN;

    while (1) {
        printf("Current state: %s\n", current_state == RED? "RED" : current_state == YELLOW? "YELLOW" : "GREEN");
        fflush(stdout);

        switch (current_state) {
            case RED:
                printf("Switching to %s\n", next_state == GREEN? "GREEN" : "YELLOW");
                fflush(stdout);
                current_state = next_state;
                break;
            case YELLOW:
                printf("Switching to %s\n", next_state == RED? "RED" : "GREEN");
                fflush(stdout);
                current_state = next_state;
                break;
            case GREEN:
                printf("Switching to %s\n", next_state == YELLOW? "YELLOW" : "RED");
                fflush(stdout);
                current_state = next_state;
                break;
        }

        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t thread_id;

    printf("Starting traffic light controller...\n");

    pthread_create(&thread_id, NULL, traffic_light_controller, NULL);

    sleep(TOTAL_CYCLE_DURATION);

    pthread_cancel(thread_id);

    printf("Stopping traffic light controller...\n");

    return 0;
}