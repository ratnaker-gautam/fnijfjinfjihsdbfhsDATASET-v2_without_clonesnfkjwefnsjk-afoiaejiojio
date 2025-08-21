//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBER_OF_THREADS 10
#define NUMBER_OF_OPERATIONS 1000000

typedef struct {
    int id;
    unsigned int operations_completed;
} thread_data_t;

void* perform_operations(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    for (int i = 0; i < NUMBER_OF_OPERATIONS; i++) {
        data->operations_completed++;
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_NUMBER_OF_THREADS];
    thread_data_t data[MAX_NUMBER_OF_THREADS];
    int rc;
    unsigned int total_operations_completed = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBER_OF_THREADS; i++) {
        data[i].id = i;
        data[i].operations_completed = 0;
        rc = pthread_create(&threads[i], NULL, perform_operations, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < MAX_NUMBER_OF_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
        total_operations_completed += data[i].operations_completed;
    }

    printf("Total operations completed: %u\n", total_operations_completed);

    return 0;
}