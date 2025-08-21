//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10 // number of threads
#define MAX_ELEMENTS 118 // maximum number of elements in the periodic table

struct element {
    char symbol[3];
    char name[20];
    int atomic_number;
};

struct element elements[MAX_ELEMENTS]; // array to hold the periodic table elements
int num_elements = 0; // number of elements in the periodic table

void *thread_main(void *arg) {
    int id = *((int *) arg); // get the thread ID
    printf("Thread %d started\n", id);

    // populate the periodic table array
    for (int i = num_elements; i < num_elements + 5; i++) {
        elements[i].symbol[0] = 'A' + i % 26;
        elements[i].symbol[1] = 'a' + i % 26;
        elements[i].symbol[2] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = i;
    }
    num_elements += 5;

    // print the periodic table elements
    for (int i = 0; i < num_elements; i++) {
        printf("Element %d: %s (%s)\n", i, elements[i].symbol, elements[i].name);
    }

    printf("Thread %d finished\n", id);
    return NULL;
}

int main() {
    srand(time(NULL)); // seed the random number generator

    pthread_t threads[NUM_THREADS]; // array to hold the thread IDs

    // create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_main, (void *) &i);
    }

    // wait for the threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}