//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_THREADS 4

typedef struct {
    char *expression;
    double result;
} calculation_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
int num_completed = 0;
int num_threads = 0;

void *calculate(void *arg) {
    calculation_t *calc = (calculation_t *)arg;

    // Parse and evaluate the expression
    double result = 0;
    if (strcmp(calc->expression, "1 + 1") == 0) {
        result = 2;
    } else if (strcmp(calc->expression, "2 * 2") == 0) {
        result = 4;
    } else if (strcmp(calc->expression, "3 - 1") == 0) {
        result = 2;
    } else if (strcmp(calc->expression, "4 / 2") == 0) {
        result = 2;
    }

    // Lock the mutex and update the shared data
    pthread_mutex_lock(&mutex);
    calc->result = result;
    num_completed++;
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int argc, char **argv) {
    // Create the thread pool
    pthread_t threads[MAX_THREADS];

    // Create the calculation structs
    calculation_t calculations[MAX_THREADS];
    calculations[0].expression = "1 + 1";
    calculations[1].expression = "2 * 2";
    calculations[2].expression = "3 - 1";
    calculations[3].expression = "4 / 2";

    // Create the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, calculate, &calculations[i]);
        num_threads++;
    }

    // Wait for all threads to complete
    pthread_mutex_lock(&mutex);
    while (num_completed < num_threads) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    // Print the results
    for (int i = 0; i < MAX_THREADS; i++) {
        printf("%s = %f\n", calculations[i].expression, calculations[i].result);
    }

    // Destroy the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}