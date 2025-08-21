//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 1000

int numbers[MAX_NUMBERS];
int last_number = 0;

sem_t mutex;
sem_t empty;
sem_t full;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, 0);
    sem_init(&full, 0, 0);
}

void push(int num) {
    sem_wait(&empty);
    sem_wait(&mutex);

    if (last_number == MAX_NUMBERS - 1) {
        sem_post(&full);
    } else {
        numbers[++last_number] = num;
    }

    sem_post(&mutex);
    sem_post(&full);
}

int pop() {
    int num;
    sem_wait(&full);
    sem_wait(&mutex);

    if (last_number == 0) {
        sem_post(&empty);
    } else {
        num = numbers[last_number--];
    }

    sem_post(&mutex);
    sem_post(&empty);

    return num;
}

void* thread_func(void* arg) {
    int thread_num = *(int*) arg;
    int num1 = 0, num2 = 1;

    while (num2 < MAX_NUMBERS) {
        push(num2);
        num2++;
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, rc;
    void* status;

    init_semaphores();

    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void*) &i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error: unable to join, %d\n", rc);
            exit(-1);
        }
    }

    printf("Fibonacci sequence:\n");
    while (pop()!= -1) {
        printf("%d ", numbers[last_number]);
    }

    return 0;
}