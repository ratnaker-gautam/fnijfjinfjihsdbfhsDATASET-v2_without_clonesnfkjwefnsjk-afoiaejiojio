//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000000
#define MAX_ITER 1000

/* Function to calculate the value of Pi using the Monte Carlo method */
double calculate_pi(int n) {
    int i, count = 0;
    double x, y;
    for (i = 0; i < n; i++) {
        x = rand() % 2 * 1.0;
        y = rand() % 2 * 1.0;
        if (x*x + y*y <= 1.0) {
            count++;
        }
    }
    return (4.0 * count) / n;
}

int main() {
    int i, j;
    double start_time, end_time, elapsed_time;
    double pi_value[MAX_ITER];
    double avg_pi_value = 0.0;

    /* Initialize the random number generator */
    srand(time(NULL));

    /* Calculate the value of Pi for different number of iterations */
    for (i = 0; i < MAX_ITER; i++) {
        /* Calculate the value of Pi for a given number of iterations */
        start_time = clock();
        pi_value[i] = calculate_pi(N);
        end_time = clock();

        /* Calculate the elapsed time */
        elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

        /* Print the results */
        printf("Iteration %d: Pi = %.6lf, Time = %.6lf seconds\n", i+1, pi_value[i], elapsed_time);

        /* Calculate the average value of Pi */
        avg_pi_value += pi_value[i];
    }

    /* Print the average value of Pi */
    avg_pi_value /= MAX_ITER;
    printf("\nAverage value of Pi = %.6lf\n", avg_pi_value);

    return 0;
}