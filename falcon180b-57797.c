//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_DATABASE_SIZE 100

typedef struct {
    int id;
    char name[50];
    int age;
} Person;

Person database[MAX_DATABASE_SIZE];
int num_persons = 0;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int i;

    for (i = thread_id; i < num_persons; i += NUM_THREADS) {
        printf("Thread %d processing person %d: %s, %d years old\n",
               thread_id, database[i].id, database[i].name, database[i].age);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    // Fill the database with sample data
    database[0].id = 1;
    strcpy(database[0].name, "John Doe");
    database[0].age = 30;
    num_persons++;

    database[1].id = 2;
    strcpy(database[1].name, "Jane Doe");
    database[1].age = 28;
    num_persons++;

    database[2].id = 3;
    strcpy(database[2].name, "Bob Smith");
    database[2].age = 25;
    num_persons++;

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}