//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define BAGS_PER_FLIGHT 100
#define FLIGHTS_PER_HOUR 10
#define BAGS_PER_HOUR (BAGS_PER_FLIGHT * FLIGHTS_PER_HOUR)

#define CONVEYOR_LENGTH 10
#define CONVEYOR_SPEED 1 // bags per second

typedef struct {
    int id;
    int flight_number;
    int destination;
} bag_t;

typedef struct {
    bag_t bags[BAGS_PER_FLIGHT];
    int num_bags;
} flight_t;

typedef struct {
    flight_t flights[FLIGHTS_PER_HOUR];
    int num_flights;
} hour_t;

typedef struct {
    hour_t hours[24];
    int num_hours;
} day_t;

// Global variables
day_t day;
pthread_mutex_t conveyor_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t conveyor_cond = PTHREAD_COND_INITIALIZER;

// Function declarations
void *generate_bags(void *arg);
void *move_bags(void *arg);
void *sort_bags(void *arg);
void *load_bags(void *arg);

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create threads
    pthread_t generate_bags_thread, move_bags_thread, sort_bags_thread, load_bags_thread;
    pthread_create(&generate_bags_thread, NULL, generate_bags, NULL);
    pthread_create(&move_bags_thread, NULL, move_bags, NULL);
    pthread_create(&sort_bags_thread, NULL, sort_bags, NULL);
    pthread_create(&load_bags_thread, NULL, load_bags, NULL);

    // Join threads
    pthread_join(generate_bags_thread, NULL);
    pthread_join(move_bags_thread, NULL);
    pthread_join(sort_bags_thread, NULL);
    pthread_join(load_bags_thread, NULL);

    // Destroy mutex and condition variable
    pthread_mutex_destroy(&conveyor_mutex);
    pthread_cond_destroy(&conveyor_cond);

    return 0;
}

// Function definitions
void *generate_bags(void *arg) {
    while (1) {
        // Create a new flight
        flight_t flight;
        flight.num_bags = BAGS_PER_FLIGHT;
        for (int i = 0; i < BAGS_PER_FLIGHT; i++) {
            flight.bags[i].id = i;
            flight.bags[i].flight_number = rand() % 10000;
            flight.bags[i].destination = rand() % 10;
        }

        // Add the flight to the day's schedule
        day.hours[day.num_hours].flights[day.hours[day.num_hours].num_flights] = flight;
        day.hours[day.num_hours].num_flights++;

        // Increment the number of hours
        day.num_hours++;

        // Sleep for an hour
        sleep(3600);
    }
}

void *move_bags(void *arg) {
    while (1) {
        // Acquire the conveyor mutex
        pthread_mutex_lock(&conveyor_mutex);

        // Wait for the conveyor to be empty
        while (day.hours[day.num_hours].num_flights == 0) {
            pthread_cond_wait(&conveyor_cond, &conveyor_mutex);
        }

        // Move the bags on the conveyor
        for (int i = 0; i < CONVEYOR_LENGTH; i++) {
            if (day.hours[day.num_hours].flights[0].num_bags > 0) {
                day.hours[day.num_hours].flights[0].bags[day.hours[day.num_hours].flights[0].num_bags - 1].id = i;
                day.hours[day.num_hours].flights[0].num_bags--;
            }
        }

        // Release the conveyor mutex
        pthread_mutex_unlock(&conveyor_mutex);

        // Signal the sort_bags thread that the conveyor is full
        pthread_cond_signal(&conveyor_cond);

        // Sleep for a second
        sleep(1);
    }
}

void *sort_bags(void *arg) {
    while (1) {
        // Acquire the conveyor mutex
        pthread_mutex_lock(&conveyor_mutex);

        // Wait for the conveyor to be full
        while (day.hours[day.num_hours].flights[0].num_bags == 0) {
            pthread_cond_wait(&conveyor_cond, &conveyor_mutex);
        }

        // Sort the bags on the conveyor
        for (int i = 0; i < CONVEYOR_LENGTH; i++) {
            for (int j = i + 1; j < CONVEYOR_LENGTH; j++) {
                if (day.hours[day.num_hours].flights[0].bags[i].destination > day.hours[day.num_hours].flights[0].bags[j].destination) {
                    bag_t temp = day.hours[day.num_hours].flights[0].bags[i];
                    day.hours[day.num_hours].flights[0].bags[i] = day.hours[day.num_hours].flights[0].bags[j];
                    day.hours[day.num_hours].flights[0].bags[j] = temp;
                }
            }
        }

        // Release the conveyor mutex
        pthread_mutex_unlock(&conveyor_mutex);

        // Signal the load_bags thread that the conveyor is sorted
        pthread_cond_signal(&conveyor_cond);

        // Sleep for a second
        sleep(1);
    }
}

void *load_bags(void *arg) {
    while (1) {
        // Acquire the conveyor mutex
        pthread_mutex_lock(&conveyor_mutex);

        // Wait for the conveyor to be sorted
        while (day.hours[day.num_hours].flights[0].num_bags > 0) {
            pthread_cond_wait(&conveyor_cond, &conveyor_mutex);
        }

        // Load the bags onto the plane
        for (int i = 0; i < CONVEYOR_LENGTH; i++) {
            day.hours[day.num_hours].flights[0].num_bags++;
        }

        // Release the conveyor mutex
        pthread_mutex_unlock(&conveyor_mutex);

        // Signal the generate_bags thread that the conveyor is empty
        pthread_cond_signal(&conveyor_cond);

        // Sleep for a second
        sleep(1);
    }
}