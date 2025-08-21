//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 16
#define NUM_ELEMENTS 1000000

typedef struct {
    int id;
    int sum;
} thread_data_t;

void* thread_function(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    int start_index = data->id * NUM_ELEMENTS / MAX_NUM_THREADS;
    int end_index = (data->id + 1) * NUM_ELEMENTS / MAX_NUM_THREADS;
    int sum = 0;
    
    for (int i = start_index; i < end_index; i++) {
        sum += i;
    }
    
    data->sum = sum;
    return NULL;
}

int main() {
    clock_t start_time, end_time;
    double total_time;
    int i;
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t data[MAX_NUM_THREADS];
    
    srand(time(NULL));
    
    for (i = 0; i < MAX_NUM_THREADS; i++) {
        data[i].id = i;
        data[i].sum = 0;
    }
    
    start_time = clock();
    
    for (i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }
    
    for (i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    end_time = clock();
    total_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    
    printf("Total time: %lf seconds\n", total_time);
    
    return 0;
}