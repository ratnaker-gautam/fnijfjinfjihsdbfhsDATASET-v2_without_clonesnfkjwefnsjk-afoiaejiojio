//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

/* Function prototypes */
double rand_double(double min, double max);
int rand_int(int min, int max);

int main() {
    int n = 1000000;
    double sum = 0;
    int count = 0;
    double pi_estimate = 0;
    double x, y;
    int i, j;
    clock_t start, end;
    double cpu_time_used;

    printf("Estimating value of pi using Monte Carlo method.\n");
    printf("Number of iterations: %d\n", n);

    start = clock();

    for (i = 0; i < n; i++) {
        x = rand_double(0, 1);
        y = rand_double(0, 1);

        if (x * x + y * y <= 1) {
            count++;
        }
    }

    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    pi_estimate = 4.0 * count / n;
    printf("Estimated value of pi: %.6f\n", pi_estimate);
    printf("CPU time used: %.6f seconds\n", cpu_time_used);

    return 0;
}

/* Function to generate a random double between min and max */
double rand_double(double min, double max) {
    return min + (max - min) * rand() / RAND_MAX;
}

/* Function to generate a random integer between min and max */
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}