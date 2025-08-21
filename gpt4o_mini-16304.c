//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NUM_CARS 5
#define ROAD_LENGTH 20

typedef struct {
    int id;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t mutex;

void *drive(void *arg)
{
    Car *car = (Car *)arg;

    while (1)
    {
        pthread_mutex_lock(&mutex);

        // Update the car position
        car->position += car->speed;

        // Check if the car is outside the road bounds
        if (car->position >= ROAD_LENGTH)
        {
            car->position = ROAD_LENGTH - 1; // Stay in bounds
        }
        else if (car->position < 0)
        {
            car->position = 0; // Stay in bounds
        }

        // Print the road state
        printf("\nRoad: ");
        for (int i = 0; i < ROAD_LENGTH; i++)
        {
            if (i == car->position)
            {
                printf("C");
            }
            else
            {
                printf("-");
            }
        }
        printf("\n");

        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

void *control_speed(void *arg)
{
    Car *car = (Car *)arg;

    while (1)
    {
        pthread_mutex_lock(&mutex);

        // Random speed change
        car->speed = rand() % 3; // Speed can be 0, 1, or 2
        
        pthread_mutex_unlock(&mutex);
        sleep(2);
    }
    return NULL;
}

int main()
{
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS];
    pthread_t speed_control_threads[NUM_CARS];
    pthread_mutex_init(&mutex, NULL);

    // Initialize and create car threads
    for (int i = 0; i < NUM_CARS; i++)
    {
        cars[i].id = i;
        cars[i].position = 0;
        cars[i].speed = 0; // Start with speed 0

        pthread_create(&car_threads[i], NULL, drive, (void *)&cars[i]);
        pthread_create(&speed_control_threads[i], NULL, control_speed, (void *)&cars[i]);
    }

    // Join the threads (this won't actually finish due to infinite loop)
    for (int i = 0; i < NUM_CARS; i++)
    {
        pthread_join(car_threads[i], NULL);
        pthread_join(speed_control_threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}