//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DATA_SIZE 1000000
#define DATA_SIZE 100000
#define MAX_VALUE 1000000
#define NUM_THREADS 4

int data[MAX_DATA_SIZE];
int num_data = 0;

void generate_random_data(int start_index) {
    srand(time(NULL));
    for (int i = start_index; i < start_index + DATA_SIZE; i++) {
        data[i] = rand() % MAX_VALUE;
    }
}

void sort_data(int thread_id, int start_index, int end_index) {
    for (int i = start_index; i < end_index; i++) {
        int temp = data[i];
        int j = i;
        while (j > start_index && data[j - 1] > temp) {
            data[j] = data[j - 1];
            j--;
        }
        data[j] = temp;
    }
}

void print_data(int start_index, int end_index) {
    for (int i = start_index; i < end_index; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int main() {
    num_data = MAX_DATA_SIZE;
    for (int i = 0; i < num_data; i++) {
        data[i] = rand() % MAX_VALUE;
    }

    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS][2];

    int chunk_size = num_data / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i][0] = i * chunk_size;
        thread_args[i][1] = (i + 1) * chunk_size - 1;
        pthread_create(&threads[i], NULL, sort_data, thread_args[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_data(0, num_data - 1);

    return 0;
}