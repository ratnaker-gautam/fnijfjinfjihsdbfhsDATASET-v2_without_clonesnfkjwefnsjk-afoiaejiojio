//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_NUM_THREADS 8

typedef struct {
    int start;
    int end;
    int sum;
} thread_data;

void *sum_thread(void *arg) {
    thread_data *data = (thread_data *) arg;
    int i;
    for (i = data->start; i <= data->end; i++) {
        data->sum += i;
    }
    return NULL;
}

int main() {
    int num_threads;
    int i;
    int total_sum = 0;
    thread_data thread_data[MAX_NUM_THREADS];
    pthread_t thread_id[MAX_NUM_THREADS];

    printf("Enter the number of threads to create: ");
    scanf("%d", &num_threads);

    srand(time(NULL));
    int arr[MAX_SIZE];
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    int chunk_size = MAX_SIZE / num_threads;
    for (i = 0; i < num_threads; i++) {
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == num_threads - 1)? MAX_SIZE : (i + 1) * chunk_size;
        thread_data[i].sum = 0;
        pthread_create(&thread_id[i], NULL, sum_thread, &thread_data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(thread_id[i], NULL);
        total_sum += thread_data[i].sum;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}