//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define NUM_PERSONS 100

typedef struct {
    int id;
    int from_floor;
    int to_floor;
} person_t;

typedef struct {
    int id;
    int current_floor;
    int direction;
    person_t *passengers[NUM_FLOORS];
    int num_passengers;
} elevator_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
elevator_t elevators[NUM_ELEVATORS];
person_t persons[NUM_PERSONS];

void *elevator_thread(void *arg) {
    elevator_t *elevator = (elevator_t *)arg;

    while (1) {
        pthread_mutex_lock(&mutex);

        while (elevator->num_passengers == 0) {
            pthread_cond_wait(&cond, &mutex);
        }

        int i;
        for (i = 0; i < NUM_FLOORS; i++) {
            if (elevator->passengers[i] != NULL) {
                elevator->current_floor = i;
                elevator->num_passengers--;
                elevator->passengers[i] = NULL;
            }
        }

        if (elevator->direction == 1) {
            elevator->current_floor++;
            if (elevator->current_floor == NUM_FLOORS) {
                elevator->direction = -1;
            }
        } else {
            elevator->current_floor--;
            if (elevator->current_floor == 0) {
                elevator->direction = 1;
            }
        }

        for (i = 0; i < NUM_FLOORS; i++) {
            if (elevator->passengers[i] != NULL) {
                elevator->num_passengers++;
            }
        }

        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}

void *person_thread(void *arg) {
    person_t *person = (person_t *)arg;

    while (1) {
        pthread_mutex_lock(&mutex);

        while (elevators[person->to_floor].num_passengers == NUM_FLOORS) {
            pthread_cond_wait(&cond, &mutex);
        }

        elevators[person->to_floor].passengers[person->from_floor] = person;
        elevators[person->to_floor].num_passengers++;

        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}

int main() {
    int i;

    for (i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].current_floor = 0;
        elevators[i].direction = 1;
        int j;
        for (j = 0; j < NUM_FLOORS; j++) {
            elevators[i].passengers[j] = NULL;
        }
        elevators[i].num_passengers = 0;
    }

    for (i = 0; i < NUM_PERSONS; i++) {
        persons[i].id = i;
        persons[i].from_floor = rand() % NUM_FLOORS;
        persons[i].to_floor = rand() % NUM_FLOORS;
    }

    pthread_t elevator_threads[NUM_ELEVATORS];
    for (i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
    }

    pthread_t person_threads[NUM_PERSONS];
    for (i = 0; i < NUM_PERSONS; i++) {
        pthread_create(&person_threads[i], NULL, person_thread, &persons[i]);
    }

    for (i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    for (i = 0; i < NUM_PERSONS; i++) {
        pthread_join(person_threads[i], NULL);
    }

    return 0;
}