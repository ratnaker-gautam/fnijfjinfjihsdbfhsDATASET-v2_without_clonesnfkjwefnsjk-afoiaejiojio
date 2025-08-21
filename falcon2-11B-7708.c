//Falcon2-11B DATASET v1.0 Category: File handling ; Style: statistical
#include <stdio.h>

typedef struct statistics {
    double mean;
    double stddev;
    double min;
    double max;
} statistics_t;

statistics_t add_statistics(statistics_t s1, statistics_t s2) {
    statistics_t result;
    result.mean = s1.mean + s2.mean;
    result.stddev = sqrt((s1.stddev * s1.stddev) + (s2.stddev * s2.stddev));
    return result;
}

statistics_t subtract_statistics(statistics_t s1, statistics_t s2) {
    statistics_t result;
    result.mean = s1.mean - s2.mean;
    result.stddev = sqrt((s1.stddev * s1.stddev) + (s2.stddev * s2.stddev));
    return result;
}

statistics_t calculate_sum_squares(int n, double* numbers) {
    statistics_t result;
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        total += numbers[i] * numbers[i];
    }
    result.mean = total / n;
    result.stddev = sqrt(total / n);
    return result;
}

statistics_t calculate_mean(int n, double* numbers) {
    statistics_t result;
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        total += numbers[i];
    }
    result.mean = total / n;
    result.stddev = sqrt((total * total) / n);
    return result;
}

int main() {
    int n = 5;
    double x[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    statistics_t st1 = calculate_mean(n, x);
    statistics_t st2 = calculate_sum_squares(n, x);
    statistics_t result = add_statistics(st1, st2);
    printf("Mean: %f, Standard Deviation: %f, Minimum: %f, Maximum: %f\n", 
           result.mean, result.stddev, result.min, result.max);
    return 0;
}