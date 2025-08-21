//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <sys/time.h>

#define ARRAY_SIZE 1000000
#define MIN_PRIME 2

typedef struct {
    uint32_t* numbers;
    size_t size;
} array_t;

bool is_prime(uint32_t num) {
    if (num <= 1) {
        return false;
    }
    for (uint32_t i = 2; i * i <= num; ++i) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

void init_array(array_t* array) {
    array->numbers = calloc(ARRAY_SIZE, sizeof(uint32_t));
    if (array->numbers == NULL) {
        fprintf(stderr, "Error allocating memory for array.\n");
        exit(EXIT_FAILURE);
    }
    array->size = ARRAY_SIZE;
}

void fill_array(array_t* array) {
    for (size_t i = 0; i < array->size; ++i) {
        array->numbers[i] = i + 1;
    }
}

void filter_primes(array_t* array) {
    size_t prime_index = 0;
    for (size_t i = 0; i < array->size; ++i) {
        if (is_prime(array->numbers[i])) {
            array->numbers[prime_index++] = array->numbers[i];
        }
    }
    array->size = prime_index;
}

void print_array(const array_t* array) {
    for (size_t i = 0; i < array->size; ++i) {
        printf("%d ", array->numbers[i]);
    }
    printf("\n");
}

int main() {
    array_t array;
    init_array(&array);
    fill_array(&array);

    struct timeval start, end;
    gettimeofday(&start, NULL);

    filter_primes(&array);

    gettimeofday(&end, NULL);
    long long time_diff = ((end.tv_sec * 1000000LL) + end.tv_usec -
                           (start.tv_sec * 1000000LL) - start.tv_usec);

    printf("Found %llu prime numbers.\n", (unsigned long long) array.size);
    printf("Time elapsed: %lld microseconds.\n", time_diff / 1000);

    print_array(&array);

    free(array.numbers);
    return EXIT_SUCCESS;
}