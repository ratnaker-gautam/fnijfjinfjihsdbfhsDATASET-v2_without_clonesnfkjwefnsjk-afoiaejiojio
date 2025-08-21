//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <math.h>

#define MAX_NUM 1000000
#define THREAD_COUNT 8

typedef struct {
    int *array;
    long long start;
    long long end;
    long long result;
} ThreadData;

void *sum_array(void *args) {
    ThreadData *data = (ThreadData *)args;
    long long sum = 0;

    for (long long i = data->start; i < data->end; ++i) {
        sum += data->array[i];
    }
    
    data->result = sum;
    return NULL;
}

void generate_random_numbers(int *array, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        array[i] = rand() % 100;
    }
}

long long calculate_sum(int *array, size_t size) {
    pthread_t threads[THREAD_COUNT];
    ThreadData thread_data[THREAD_COUNT];
    long long total_sum = 0;

    for (int i = 0; i < THREAD_COUNT; ++i) {
        thread_data[i].array = array;
        thread_data[i].start = (size / THREAD_COUNT) * i;
        thread_data[i].end = (i == THREAD_COUNT - 1) ? size : (size / THREAD_COUNT) * (i + 1);
        thread_data[i].result = 0;
        
        if (pthread_create(&threads[i], NULL, sum_array, &thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < THREAD_COUNT; ++i) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].result;
    }

    return total_sum;
}

double calculate_average(long long sum, size_t size) {
    return (double)sum / size;
}

double calculate_standard_deviation(int *array, size_t size, double mean) {
    double sum_squared_diff = 0.0;

    for (size_t i = 0; i < size; ++i) {
        double diff = array[i] - mean;
        sum_squared_diff += diff * diff;
    }

    return sqrt(sum_squared_diff / size);
}

void save_results_to_file(const char *filename, long long sum, double average, double stddev) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Could not open file for writing\n");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Sum: %lld\n", sum);
    fprintf(file, "Average: %.2f\n", average);
    fprintf(file, "Standard Deviation: %.2f\n", stddev);
    fclose(file);
}

int main() {
    srand(time(NULL));
    int *numbers = malloc(MAX_NUM * sizeof(int));
    if (!numbers) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    generate_random_numbers(numbers, MAX_NUM);

    long long sum = calculate_sum(numbers, MAX_NUM);
    double average = calculate_average(sum, MAX_NUM);
    double stddev = calculate_standard_deviation(numbers, MAX_NUM, average);

    printf("Sum: %lld\n", sum);
    printf("Average: %.2f\n", average);
    printf("Standard Deviation: %.2f\n", stddev);

    save_results_to_file("results.txt", sum, average, stddev);

    free(numbers);
    return EXIT_SUCCESS;
}