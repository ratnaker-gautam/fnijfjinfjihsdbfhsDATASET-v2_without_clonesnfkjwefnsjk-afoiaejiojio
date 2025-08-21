//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

typedef struct {
    int current_floor;
    int destination_floor;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} elevator;

elevator elevators[NUM_ELEVATORS];
pthread_mutex_t floor_mutex[NUM_FLOORS];
int num_people_on_floor[NUM_FLOORS];

void *elevator_thread(void *arg) {
    int elevator_id = (int)arg;
    while (1) {
        // Check if there are any people waiting on any floor
        for (int i = 0; i < NUM_FLOORS; i++) {
            pthread_mutex_lock(&floor_mutex[i]);
            if (num_people_on_floor[i] > 0) {
                // Found someone waiting, go to that floor
                elevators[elevator_id].destination_floor = i;
                pthread_mutex_unlock(&floor_mutex[i]);
                break;
            }
            pthread_mutex_unlock(&floor_mutex[i]);
        }

        // If there is no one waiting, wait for someone to call the elevator
        if (elevators[elevator_id].destination_floor == -1) {
            pthread_mutex_lock(&elevators[elevator_id].mutex);
            pthread_cond_wait(&elevators[elevator_id].cond, &elevators[elevator_id].mutex);
            pthread_mutex_unlock(&elevators[elevator_id].mutex);
        }

        // Go to the destination floor
        while (elevators[elevator_id].current_floor != elevators[elevator_id].destination_floor) {
            if (elevators[elevator_id].current_floor < elevators[elevator_id].destination_floor) {
                elevators[elevator_id].current_floor++;
            } else {
                elevators[elevator_id].current_floor--;
            }
            sleep(1);
        }

        // Let the people on the elevator off
        pthread_mutex_lock(&floor_mutex[elevators[elevator_id].current_floor]);
        num_people_on_floor[elevators[elevator_id].current_floor] -= 1;
        pthread_mutex_unlock(&floor_mutex[elevators[elevator_id].current_floor]);

        // Set the destination floor to -1 to indicate that the elevator is empty
        elevators[elevator_id].destination_floor = -1;
    }
}

void *person_thread(void *arg) {
    int floor = (int)arg;
    while (1) {
        // Sleep for a random amount of time
        sleep(rand() % 5);

        // Call the elevator
        pthread_mutex_lock(&floor_mutex[floor]);
        num_people_on_floor[floor] += 1;
        pthread_mutex_unlock(&floor_mutex[floor]);

        // Wait for the elevator to arrive
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            pthread_mutex_lock(&elevators[i].mutex);
            if (elevators[i].destination_floor == floor) {
                pthread_cond_signal(&elevators[i].cond);
            }
            pthread_mutex_unlock(&elevators[i].mutex);
        }
    }
}

int main() {
    // Initialize the elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        pthread_mutex_init(&elevators[i].mutex, NULL);
        pthread_cond_init(&elevators[i].cond, NULL);
    }

    // Initialize the floor mutexes
    for (int i = 0; i < NUM_FLOORS; i++) {
        pthread_mutex_init(&floor_mutex[i], NULL);
    }

    // Initialize the number of people on each floor
    for (int i = 0; i < NUM_FLOORS; i++) {
        num_people_on_floor[i] = 0;
    }

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *)i);
    }

    // Create the person threads
    pthread_t person_threads[NUM_FLOORS];
    for (int i = 0; i < NUM_FLOORS; i++) {
        pthread_create(&person_threads[i], NULL, person_thread, (void *)i);
    }

    // Join the threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }
    for (int i = 0; i < NUM_FLOORS; i++) {
        pthread_join(person_threads[i], NULL);
    }

    return 0;
}