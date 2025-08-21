//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_CARS 5
#define GREEN_LIGHT_DURATION 5 // seconds
#define RED_LIGHT_DURATION 3    // seconds

sem_t northSouthLight, eastWestLight;

void *car(void *direction) {
    char *dir = (char *)direction;
    printf("%s approaching intersection.\n", dir);
    
    if (strcmp(dir, "North") == 0 || strcmp(dir, "South") == 0) {
        sem_wait(&northSouthLight);
        printf("%s is passing through the intersection.\n", dir);
        sleep(1); // Simulating the time taken to pass
        printf("%s has passed through the intersection.\n", dir);
        sem_post(&northSouthLight);
    } else if (strcmp(dir, "East") == 0 || strcmp(dir, "West") == 0) {
        sem_wait(&eastWestLight);
        printf("%s is passing through the intersection.\n", dir);
        sleep(1); // Simulating the time taken to pass
        printf("%s has passed through the intersection.\n", dir);
        sem_post(&eastWestLight);
    }

    pthread_exit(NULL);
}

void *trafficLight(void *lightDirection) {
    char *dir = (char *)lightDirection;

    while (1) {
        if (strcmp(dir, "NorthSouth") == 0) {
            printf("North-South light is GREEN.\n");
            sem_post(&northSouthLight);
            sleep(GREEN_LIGHT_DURATION); // Green light duration
            printf("North-South light is RED.\n");
            sem_wait(&northSouthLight);
            sleep(RED_LIGHT_DURATION); // Red light duration

        } else if (strcmp(dir, "EastWest") == 0) {
            printf("East-West light is GREEN.\n");
            sem_post(&eastWestLight);
            sleep(GREEN_LIGHT_DURATION); // Green light duration
            printf("East-West light is RED.\n");
            sem_wait(&eastWestLight);
            sleep(RED_LIGHT_DURATION); // Red light duration
        }
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t trafficLightNS, trafficLightEW;
    pthread_t cars[MAX_CARS * 4]; // 4 directions

    sem_init(&northSouthLight, 0, 0);
    sem_init(&eastWestLight, 0, 0);

    pthread_create(&trafficLightNS, NULL, trafficLight, "NorthSouth");
    pthread_create(&trafficLightEW, NULL, trafficLight, "EastWest");

    char *directions[4] = {"North", "South", "East", "West"};
    srand(time(NULL));

    for (int i = 0; i < MAX_CARS; i++) {
        for (int j = 0; j < 4; j++) {
            usleep(rand() % 1000000); // Random delay in microseconds
            pthread_create(&cars[i * 4 + j], NULL, car, directions[j]);
        }
    }

    for (int i = 0; i < MAX_CARS * 4; i++) {
        pthread_join(cars[i], NULL);
    }

    pthread_cancel(trafficLightNS);
    pthread_cancel(trafficLightEW);
    pthread_join(trafficLightNS, NULL);
    pthread_join(trafficLightEW, NULL);

    sem_destroy(&northSouthLight);
    sem_destroy(&eastWestLight);

    return 0;
}