//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5

// Function prototypes
void *weather(void *arg);
void init_weather(void);

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_id;

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    for (thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
        pthread_create(&threads[thread_id], NULL, weather, (void *)thread_id);
    }

    // Join threads
    for (thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
        pthread_join(threads[thread_id], NULL);
    }

    return 0;
}

// Weather simulation for each thread
void *weather(void *arg) {
    int thread_id = (int)arg;
    int temp, humidity, wind_speed;

    // Simulate weather for 10 days
    for (int day = 1; day <= 10; day++) {
        printf("Thread %d, Day %d:\n", thread_id, day);

        // Randomly generate temperature, humidity, and wind speed
        temp = rand() % 101;
        humidity = rand() % 101;
        wind_speed = rand() % 101;

        printf("Temperature: %d\n", temp);
        printf("Humidity: %d\n", humidity);
        printf("Wind Speed: %d\n", wind_speed);
        printf("\n");

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

// Initialize weather conditions
void init_weather() {
    printf("Initializing weather...\n");
    sleep(2);
}