//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_DIGITS 10

typedef struct {
    int num_digits;
    int sum;
} number_t;

void generate_random_number(int num_digits, number_t *number) {
    int i;
    for (i = 0; i < num_digits; i++) {
        number->num_digits = rand() % MAX_DIGITS + 1;
        number->sum = 0;
    }
}

int calculate_sum(number_t *number) {
    int i, sum = 0;
    for (i = 0; i < number->num_digits; i++) {
        sum += rand() % 10;
    }
    number->sum = sum;
    return sum;
}

void print_number(number_t *number) {
    int i;
    for (i = 0; i < number->num_digits; i++) {
        printf("%d", rand() % 10);
    }
    printf("\n");
}

int main() {
    number_t number;
    int i, sum = 0;
    clock_t start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < MAX_NUMBERS; i++) {
        generate_random_number(MAX_DIGITS, &number);
        sum += calculate_sum(&number);
    }

    printf("Sum of %d random numbers: %d\n", MAX_NUMBERS, sum);

    start_time = clock();
    for (i = 0; i < MAX_NUMBERS; i++) {
        generate_random_number(MAX_DIGITS, &number);
        calculate_sum(&number);
        print_number(&number);
    }
    end_time = clock();

    printf("Execution time: %f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}