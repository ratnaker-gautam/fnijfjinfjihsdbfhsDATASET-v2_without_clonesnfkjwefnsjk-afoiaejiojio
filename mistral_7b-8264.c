//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000000

typedef struct {
    const char *name;
    void (*func)(double *a, double *b, double *result, double *temp);
} Function;

void add(double *a, double *b, double *result, double *temp) {
    *result = *a + *b;
}

void subtract(double *a, double *b, double *result, double *temp) {
    *result = *a - *b;
}

void multiply(double *a, double *b, double *result, double *temp) {
    *result = *a * *b;
}

void divide(double *a, double *b, double *result, double *temp) {
    *result = *a / *b;
}

void square(double *a, double *b, double *result, double *temp) {
    *result = pow(*a, 2);
}

void square_root(double *a, double *b, double *result, double *temp) {
    *result = sqrt(*a);
}

Function functions[] = {
    {"Addition", add},
    {"Subtraction", subtract},
    {"Multiplication", multiply},
    {"Division", divide},
    {"Squaring", square},
    {"Square root", square_root},
};

int main() {
    double a[N], b[N], result[N], temp[N];
    clock_t start, end;
    int i;

    srand(time(NULL));

    printf("Benchmarking results:\n");

    for (i = 0; i < 6; i++) {
        printf("%s:\n", functions[i].name);
        start = clock();
        for (int j = 0; j < N; j++) {
            a[j] = (double) rand() / RAND_MAX;
            b[j] = (double) rand() / RAND_MAX;
            functions[i].func(&a[j], &b[j], &result[j], &temp[j]);
        }
        end = clock();

        double time_diff = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Time taken: %.12f seconds.\n", time_diff);
    }

    return 0;
}