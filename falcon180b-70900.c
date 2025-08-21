//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 1000000
#define MAX_NUM_THREADS 16

typedef struct {
    int start;
    int end;
} thread_data;

void *sum_array(void *arg) {
    int *array = (int *) arg;
    int start = ((thread_data *) arg)->start;
    int end = ((thread_data *) arg)->end;
    int sum = 0;

    for(int i = start; i <= end; i++) {
        sum += array[i];
    }

    pthread_exit((void *) sum);
}

int main() {
    int num_threads, array_size;
    int *array;
    int *results;
    int total_sum = 0;
    int i;

    printf("Enter the size of the array: ");
    scanf("%d", &array_size);

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    array = (int *) malloc(array_size * sizeof(int));
    results = (int *) malloc(num_threads * sizeof(int));

    srand(time(NULL));

    for(i = 0; i < array_size; i++) {
        array[i] = rand() % 100;
    }

    for(i = 0; i < num_threads; i++) {
        thread_data *data = (thread_data *) malloc(sizeof(thread_data));
        data->start = i * (array_size / num_threads);
        data->end = (i == num_threads - 1)? array_size - 1 : (i + 1) * (array_size / num_threads) - 1;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, sum_array, (void *) data);
        pthread_join(thread_id, (void **) &results[i]);
    }

    for(i = 0; i < num_threads; i++) {
        total_sum += results[i];
    }

    printf("The sum of the array is %d\n", total_sum);

    free(array);
    free(results);

    return 0;
}