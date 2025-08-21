//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

typedef struct FitnessData {
    int steps;
    float distance; // in kilometers
    float waterIntake; // in liters
} FitnessData;

FitnessData data = {0, 0.0f, 0.0f};
pthread_mutex_t lock;

void* updateSteps(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        data.steps += rand() % 10; // Simulate step count
        pthread_mutex_unlock(&lock);
        sleep(1); // Wait for 1 second
    }
    return NULL;
}

void* updateDistance(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        data.distance += (float)(rand() % 10) / 100; // Simulate running distance in km
        pthread_mutex_unlock(&lock);
        sleep(5); // Update every 5 seconds
    }
    return NULL;
}

void* updateWaterIntake(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        data.waterIntake += (float)(rand() % 3) / 10; // Simulate water intake in liters
        if (data.waterIntake > 3.0f) {
            data.waterIntake = 3.0f; // Cap water intake
        }
        pthread_mutex_unlock(&lock);
        sleep(3); // Update every 3 seconds
    }
    return NULL;
}

void* displayData(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        printf("\rSteps: %d | Distance: %.2f km | Water Intake: %.2f L", 
               data.steps, data.distance, data.waterIntake);
        fflush(stdout);
        pthread_mutex_unlock(&lock);
        sleep(2); // Display every 2 seconds
    }
    return NULL;
}

int main() {
    pthread_t stepThread, distanceThread, waterIntakeThread, displayThread;

    pthread_mutex_init(&lock, NULL);

    // Seed random number generator
    srand(time(0));

    pthread_create(&stepThread, NULL, updateSteps, NULL);
    pthread_create(&distanceThread, NULL, updateDistance, NULL);
    pthread_create(&waterIntakeThread, NULL, updateWaterIntake, NULL);
    pthread_create(&displayThread, NULL, displayData, NULL);

    // Join threads (in this particular case, never ends)
    pthread_join(stepThread, NULL);
    pthread_join(distanceThread, NULL);
    pthread_join(waterIntakeThread, NULL);
    pthread_join(displayThread, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}