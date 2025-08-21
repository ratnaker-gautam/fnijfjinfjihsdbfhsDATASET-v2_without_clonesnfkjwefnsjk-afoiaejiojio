//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_NUM_THREADS 10

struct v {
    int id;
    int value;
};

void *runner(void *param);

int main() {
    int num_threads = 0;
    pthread_t threads[MAX_NUM_THREADS];
    struct v values[MAX_SIZE];
    int i = 0;

    // Initialize random seed
    srand(time(NULL));

    // Populate array with random values
    for (i = 0; i < MAX_SIZE; i++) {
        values[i].id = i;
        values[i].value = rand() % 100;
    }

    // Start threads
    while (num_threads < MAX_NUM_THREADS && i < MAX_SIZE) {
        pthread_create(&threads[num_threads], NULL, runner, &values[i]);
        i++;
        num_threads++;
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    struct v *value = param;
    int id = value->id;
    int value_copy = value->value;

    // Perform bitwise operations on value
    value_copy = ~value_copy;
    value_copy &= 0x55;
    value_copy |= 0xAA;
    value_copy ^= 0x33;

    // Print results
    printf("Thread %d processed value %d (%x) and got %d (%x)\n", id, value->value, value->value, value_copy, value_copy);

    return NULL;
}