//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PHILOSOPHERS 5
#define THINKING_TIME 2
#define EATING_TIME 2

pthread_mutex_t forks[NUM_PHILOSOPHERS];

void* philosopher_activity(void* num) {
    int philosopher_num = *(int*)num;

    while(1) {
        // Think for a while
        printf("Philosopher %d is thinking.\n", philosopher_num);
        sleep(THINKING_TIME);

        // Pick up forks
        int left_fork = philosopher_num;
        int right_fork = (philosopher_num + 1) % NUM_PHILOSOPHERS;

        // Pick up the left fork
        pthread_mutex_lock(&forks[left_fork]);
        printf("Philosopher %d picked up left fork %d.\n", philosopher_num, left_fork);

        // Pick up the right fork
        pthread_mutex_lock(&forks[right_fork]);
        printf("Philosopher %d picked up right fork %d.\n", philosopher_num, right_fork);

        // Eat for a while
        printf("Philosopher %d is eating.\n", philosopher_num);
        sleep(EATING_TIME);

        // Put down right fork
        pthread_mutex_unlock(&forks[right_fork]);
        printf("Philosopher %d put down right fork %d.\n", philosopher_num, right_fork);

        // Put down left fork
        pthread_mutex_unlock(&forks[left_fork]);
        printf("Philosopher %d put down left fork %d.\n", philosopher_num, left_fork);
    }

    return NULL;
}

int main() {
    pthread_t philosophers[NUM_PHILOSOPHERS];
    int philosopher_ids[NUM_PHILOSOPHERS];

    // Initialize mutexes for the forks
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_init(&forks[i], NULL);
    }

    // Create philosopher threads
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        philosopher_ids[i] = i;
        if (pthread_create(&philosophers[i], NULL, philosopher_activity, &philosopher_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread for philosopher %d.\n", i);
            return 1;
        }
    }

    // Join philosopher threads (optional in this demo, just to keep it neat)
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_join(philosophers[i], NULL);
    }

    // Destroy mutexes
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_destroy(&forks[i]);
    }

    return 0;
}