//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <assert.h>

#define NFLOORS 10
#define MAX_PASSENGERS 10

typedef struct{
    int floor;
    int direction;
    int num_passengers;
}Elevator;

Elevator elevator = {0, 0, 0};

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *passenger(void *arg){
    int floor = rand() % NFLOORS;
    int direction = rand() % 2;

    pthread_mutex_lock(&mutex);
    while(elevator.floor != floor || elevator.direction != direction){
        pthread_cond_wait(&cond, &mutex);
    }
    elevator.num_passengers++;
    pthread_mutex_unlock(&mutex);

    pthread_mutex_lock(&mutex);
    elevator.num_passengers--;
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void *elevator_thread(void *arg){
    while(1){
        pthread_mutex_lock(&mutex);
        if(elevator.num_passengers == 0){
            pthread_cond_wait(&cond, &mutex);
        }
        elevator.floor += elevator.direction;
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(){
    srand(time(NULL));

    pthread_t elevator_thread_id;
    pthread_create(&elevator_thread_id, NULL, elevator_thread, NULL);

    for(int i = 0; i < MAX_PASSENGERS; i++){
        pthread_t passenger_thread_id;
        pthread_create(&passenger_thread_id, NULL, passenger, NULL);
    }

    pthread_join(elevator_thread_id, NULL);

    return 0;
}