//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Struct to hold data for each thread
struct thread_data {
    int id;
    int sum;
};

// Function to be executed by each thread
void *sum_thread(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i;
    for(i=0; i<100000; i++) {
        data->sum += i;
    }
    printf("Thread %d completed with sum %d\n", data->id, data->sum);
    pthread_exit(0);
}

int main() {
    int i, ret;
    pthread_t threads[10];
    struct thread_data data[10];

    // Initialize data for each thread
    for(i=0; i<10; i++) {
        data[i].id = i+1;
        data[i].sum = 0;
    }

    // Create 10 threads
    for(i=0; i<10; i++) {
        ret = pthread_create(&threads[i], NULL, sum_thread, (void *)&data[i]);
        if(ret!= 0) {
            printf("Error: Unable to create thread %d\n", i+1);
            exit(1);
        }
    }

    // Join with each thread
    for(i=0; i<10; i++) {
        ret = pthread_join(threads[i], NULL);
        if(ret!= 0) {
            printf("Error: Unable to join with thread %d\n", i+1);
            exit(1);
        }
    }

    printf("All threads completed successfully.\n");
    return 0;
}