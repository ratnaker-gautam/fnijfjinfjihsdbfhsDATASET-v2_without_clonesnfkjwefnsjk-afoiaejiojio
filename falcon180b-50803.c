//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 1000

// Structure for passing data to threads
struct v {
    int x, y;
};

// Function to be executed by each thread
void *runner(void *param) {
    struct v *data = param;
    int x = data->x;
    int y = data->y;

    // Do some computation here
    int result = x + y;

    // Print the result
    printf("Result for (%d, %d): %d\n", x, y, result);

    return NULL;
}

// Main function
int main() {
    pthread_t threads[MAX];
    struct v data[MAX];
    int i, j;

    // Initialize random data
    for (i = 0; i < MAX; i++) {
        data[i].x = rand() % 100;
        data[i].y = rand() % 100;
    }

    // Create threads
    for (i = 0; i < MAX; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    // Join threads
    for (i = 0; i < MAX; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}