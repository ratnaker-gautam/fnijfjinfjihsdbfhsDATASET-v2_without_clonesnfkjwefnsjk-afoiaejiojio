//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: distributed
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>
#include<time.h>

#define MAX 10
#define WAITING 0
#define HUNGRY 1
#define EATING 2
#define LEAVING 3

typedef struct {
    int state;
    int phil;
    int time_to_eat;
    int time_to_leave;
} phil_data;

void* phil(void* arg) {
    phil_data* data = (phil_data*) arg;
    int i;
    for(i=0; i<data->time_to_eat; i++) {
        printf("Philosopher %d is thinking...\n", data->phil);
        sleep(1);
    }
    printf("Philosopher %d is hungry and starts eating...\n", data->phil);
    sem_post(&data->state);
    sleep(data->time_to_eat);
    printf("Philosopher %d is full and leaves the table...\n", data->phil);
    sem_post(&data->state);
    pthread_exit(0);
}

int main() {
    int i;
    pthread_t thread_id[MAX];
    phil_data data[MAX];
    sem_t state;

    // Initialize semaphore
    sem_init(&state, 0, 0);

    // Initialize philosopher data
    for(i=0; i<MAX; i++) {
        data[i].state = WAITING;
        data[i].phil = i+1;
        data[i].time_to_eat = rand()%5+1;
        data[i].time_to_leave = rand()%5+1;
    }

    // Create philosopher threads
    for(i=0; i<MAX; i++) {
        pthread_create(&thread_id[i], NULL, phil, (void*)&data[i]);
        sleep(1);
    }

    // Wait for all philosophers to finish
    for(i=0; i<MAX; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}