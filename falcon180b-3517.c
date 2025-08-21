//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/time.h>
#include <sys/resource.h>

#define N 10
#define THINK_TIME 2
#define EAT_TIME 5

sem_t mutex;
sem_t empty;
sem_t full;

int count = 0;
int finished = 0;
int eating = 0;

void init() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, N);
    sem_init(&full, 0, 0);
}

void take_fork() {
    sem_wait(&mutex);
    if (count >= N) {
        printf("No forks available.\n");
        sem_post(&mutex);
    } else {
        count++;
        printf("Philosopher %d took fork %d.\n", getpid(), count);
        sem_post(&mutex);
    }
}

void put_fork() {
    sem_wait(&mutex);
    count--;
    printf("Philosopher %d put down fork %d.\n", getpid(), count);
    if (eating == 0) {
        sem_post(&full);
    }
    sem_post(&mutex);
}

void eat() {
    sem_wait(&empty);
    sem_wait(&mutex);
    eating = 1;
    printf("Philosopher %d is eating.\n", getpid());
    sleep(EAT_TIME);
    eating = 0;
    sem_post(&mutex);
    sem_post(&full);
}

void think() {
    int i;
    for (i = 0; i < THINK_TIME; i++) {
        printf("Philosopher %d is thinking.\n", getpid());
        sleep(1);
    }
}

void philosopher(int id) {
    int i;
    for (i = 0; i < 5; i++) {
        think();
        take_fork();
        eat();
        put_fork();
    }
}

int main() {
    int i;
    pthread_t threads[N];

    init();

    for (i = 0; i < N; i++) {
        pthread_create(&threads[i], NULL, philosopher, (void*)i);
    }

    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}