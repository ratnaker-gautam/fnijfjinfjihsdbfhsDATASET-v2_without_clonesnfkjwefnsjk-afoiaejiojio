//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000

void generate_random_data(int* data, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 100;
    }
}

void print_data(int* data, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

double calculate_mean(int* data, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum / size;
}

double calculate_variance(int* data, int size) {
    double mean = calculate_mean(data, size);
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += pow(data[i] - mean, 2);
    }
    return sum / size;
}

void benchmark(int* data, int size, double (*func)(int*, int), char* name) {
    clock_t start, end;
    double time_spent;

    start = clock();
    (*func)(data, size);
    end = clock();

    time_spent = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("%s took %.6f seconds to complete.\n", name, time_spent);
}

int main() {
    int data[SIZE];

    generate_random_data(data, SIZE);

    printf("Random data:\n");
    print_data(data, SIZE);

    benchmark(data, SIZE, calculate_mean, "Calculate mean");
    benchmark(data, SIZE, calculate_variance, "Calculate variance");

    return 0;
}