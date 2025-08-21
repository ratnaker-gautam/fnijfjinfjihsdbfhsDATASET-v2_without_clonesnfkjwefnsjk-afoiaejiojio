//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITERATIONS 100000
#define STRING_LEN 20

void benchmark_function(void);
void fill_array(int arr[], int size);

int main() {
    int i, j, k;
    char str[STRING_LEN];
    int arr[MAX_ITERATIONS];

    srand(time(NULL));

    for (i = 0; i < MAX_ITERATIONS; i++) {
        arr[i] = rand() % 10;
    }

    fill_array(arr, MAX_ITERATIONS);

    benchmark_function();

    for (i = 0; i < MAX_ITERATIONS; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void fill_array(int arr[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        arr[i] = i * 2;
    }
}

void benchmark_function(void) {
    int i, j;
    char str[STRING_LEN];

    for (i = 0; i < MAX_ITERATIONS; i++) {
        for (j = 0; j < STRING_LEN; j++) {
            str[j] = 'a' + (rand() % 26);
        }
        printf("%s\n", str);
    }
}