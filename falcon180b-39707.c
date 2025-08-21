//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

typedef enum {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
} LightColor;

void *trafficLightController(void *arg) {
    LightColor currentLight = RED_LIGHT;
    int cycleCount = 0;

    while (1) {
        printf("Current light: %s\n", currentLight == RED_LIGHT? "Red" : currentLight == YELLOW_LIGHT? "Yellow" : "Green");
        fflush(stdout);

        switch (currentLight) {
            case RED_LIGHT:
                printf("Switching to yellow light...\n");
                currentLight = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Switching to green light...\n");
                currentLight = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Switching to red light...\n");
                currentLight = RED_LIGHT;
                break;
        }

        cycleCount++;
        if (cycleCount == TOTAL_CYCLE_DURATION) {
            cycleCount = 0;
        }

        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threadId;
    int threadReturnValue;

    printf("Starting traffic light controller...\n");

    threadReturnValue = pthread_create(&threadId, NULL, trafficLightController, NULL);
    if (threadReturnValue!= 0) {
        printf("Error creating thread: %d\n", threadReturnValue);
        return 1;
    }

    printf("Traffic light controller started successfully!\n");

    return 0;
}