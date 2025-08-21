//Falcon-180B DATASET v1.0 Category: Sorting ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_NUM 1000
#define NUM_THREADS 4

int arr[MAX_NUM];
int sorted_arr[MAX_NUM];

struct thread_data {
    int start;
    int end;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int start = data->start;
    int end = data->end;
    int i;

    for (i = start; i <= end; i++) {
        sorted_arr[i] = arr[i];
    }

    for (i = start; i <= end - 1; i++) {
        int j = i + 1;
        while (j <= end && sorted_arr[j] < sorted_arr[i]) {
            int temp = sorted_arr[i];
            sorted_arr[i] = sorted_arr[j];
            sorted_arr[j] = temp;
            j++;
        }
    }

    pthread_exit(0);
}

int main() {
    int i;
    srand(time(0));

    for (i = 0; i < MAX_NUM; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array:\n");
    for (i = 0; i < MAX_NUM; i++) {
        printf("%d ", arr[i]);
    }

    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    int chunk_size = MAX_NUM / NUM_THREADS;
    for (i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == NUM_THREADS - 1)? MAX_NUM - 1 : (i + 1) * chunk_size - 1;
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nSorted array:\n");
    for (i = 0; i < MAX_NUM; i++) {
        printf("%d ", sorted_arr[i]);
    }

    return 0;
}