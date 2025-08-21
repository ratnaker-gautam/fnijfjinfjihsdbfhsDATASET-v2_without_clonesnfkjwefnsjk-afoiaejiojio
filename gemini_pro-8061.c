//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

// Weather conditions and their probabilities
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3
int probabilities[] = {50, 30, 15, 5};

// Semaphore to protect the weather condition
sem_t weather_sem;

// Thread function to simulate the weather
void *weather_thread(void *arg)
{
    while (1)
    {
        // Acquire the semaphore
        sem_wait(&weather_sem);

        // Generate a random number to determine the weather condition
        int r = rand() % 100;

        // Set the weather condition
        int weather;
        if (r < probabilities[SUNNY])
            weather = SUNNY;
        else if (r < probabilities[SUNNY] + probabilities[CLOUDY])
            weather = CLOUDY;
        else if (r < probabilities[SUNNY] + probabilities[CLOUDY] + probabilities[RAINY])
            weather = RAINY;
        else
            weather = SNOWY;

        // Print the weather condition
        switch (weather)
        {
        case SUNNY:
            printf("The weather is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy.\n");
            break;
        case RAINY:
            printf("The weather is rainy.\n");
            break;
        case SNOWY:
            printf("The weather is snowy.\n");
            break;
        }

        // Release the semaphore
        sem_post(&weather_sem);

        // Sleep for a random amount of time
        usleep(rand() % 1000000);
    }

    return NULL;
}

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the semaphore
    sem_init(&weather_sem, 0, 1);

    // Create a thread to simulate the weather
    pthread_t weather_thread_id;
    pthread_create(&weather_thread_id, NULL, weather_thread, NULL);

    // Wait for the weather thread to finish
    pthread_join(weather_thread_id, NULL);

    // Destroy the semaphore
    sem_destroy(&weather_sem);

    return 0;
}