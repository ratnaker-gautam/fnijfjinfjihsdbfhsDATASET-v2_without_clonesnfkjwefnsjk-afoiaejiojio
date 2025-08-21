//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

// Define the number of bags and the size of the conveyor belt
#define NUM_BAGS 100
#define CONVEYOR_BELT_SIZE 10

// Define the semaphores
sem_t conveyor_belt_mutex;
sem_t loading_area_mutex;
sem_t unloading_area_mutex;

// Define the threads
pthread_t loading_thread;
pthread_t unloading_thread;

// Define the bag structure
typedef struct
{
    int id;
    int weight;
    int destination;
} bag_t;

// Define the conveyor belt
bag_t conveyor_belt[CONVEYOR_BELT_SIZE];

// Define the loading area
bag_t loading_area[NUM_BAGS];

// Define the unloading area
bag_t unloading_area[NUM_BAGS];

// Function to load bags onto the conveyor belt
void *load_bags(void *args)
{
    // Get the current time
    time_t start_time = time(NULL);

    // Load bags onto the conveyor belt until the loading area is empty
    while (sem_wait(&loading_area_mutex) == 0)
    {
        // Get the next bag from the loading area
        bag_t bag = loading_area[0];

        // Move the bag to the conveyor belt
        conveyor_belt[0] = bag;

        // Remove the bag from the loading area
        for (int i = 0; i < NUM_BAGS - 1; i++)
        {
            loading_area[i] = loading_area[i + 1];
        }

        // Signal that the conveyor belt is no longer empty
        sem_post(&conveyor_belt_mutex);

        // Sleep for a random amount of time to simulate the time it takes to load a bag
        usleep(rand() % 1000000);

        // Get the current time
        time_t end_time = time(NULL);

        // Print the time it took to load the bag
        printf("Loaded bag %d onto the conveyor belt in %ld seconds\n", bag.id, end_time - start_time);
    }

    return NULL;
}

// Function to unload bags from the conveyor belt
void *unload_bags(void *args)
{
    // Get the current time
    time_t start_time = time(NULL);

    // Unload bags from the conveyor belt until the unloading area is full
    while (sem_wait(&unloading_area_mutex) == 0)
    {
        // Get the next bag from the conveyor belt
        bag_t bag = conveyor_belt[0];

        // Move the bag to the unloading area
        unloading_area[0] = bag;

        // Remove the bag from the conveyor belt
        for (int i = 0; i < CONVEYOR_BELT_SIZE - 1; i++)
        {
            conveyor_belt[i] = conveyor_belt[i + 1];
        }

        // Signal that the conveyor belt is no longer full
        sem_post(&conveyor_belt_mutex);

        // Sleep for a random amount of time to simulate the time it takes to unload a bag
        usleep(rand() % 1000000);

        // Get the current time
        time_t end_time = time(NULL);

        // Print the time it took to unload the bag
        printf("Unloaded bag %d from the conveyor belt in %ld seconds\n", bag.id, end_time - start_time);
    }

    return NULL;
}

int main()
{
    // Initialize the semaphores
    sem_init(&conveyor_belt_mutex, 0, 0);
    sem_init(&loading_area_mutex, 0, 1);
    sem_init(&unloading_area_mutex, 0, 1);

    // Initialize the random number generator
    srand(time(NULL));

    // Create the loading thread
    pthread_create(&loading_thread, NULL, load_bags, NULL);

    // Create the unloading thread
    pthread_create(&unloading_thread, NULL, unload_bags, NULL);

    // Wait for the loading and unloading threads to finish
    pthread_join(loading_thread, NULL);
    pthread_join(unloading_thread, NULL);

    // Destroy the semaphores
    sem_destroy(&conveyor_belt_mutex);
    sem_destroy(&loading_area_mutex);
    sem_destroy(&unloading_area_mutex);

    return 0;
}