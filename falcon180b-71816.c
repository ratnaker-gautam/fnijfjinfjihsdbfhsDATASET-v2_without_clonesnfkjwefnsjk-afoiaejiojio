//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_KEYS 1000

typedef struct {
    int id;
    char name[20];
    int age;
} Person;

Person people[MAX_KEYS];
int num_people = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *thread_func(void *arg) {
    int i;
    for (i = 0; i < 10; i++) {
        pthread_mutex_lock(&lock);
        printf("Thread %d is accessing the database...\n", *(int *) arg);
        pthread_mutex_unlock(&lock);
        sleep(1);
    }
    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[MAX_THREADS];

    // Initialize people data
    for (i = 0; i < MAX_KEYS; i++) {
        people[i].id = i;
        sprintf(people[i].name, "Person %d", i);
        people[i].age = i * 10;
    }

    // Start threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}