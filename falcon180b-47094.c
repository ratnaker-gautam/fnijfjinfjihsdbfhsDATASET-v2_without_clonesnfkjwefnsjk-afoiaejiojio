//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: happy
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function to calculate the sum of a geometric series
double geometric_series_sum(double a, double r, int n) {
    double sum = 0;
    for(int i = 0; i < n; i++) {
        sum += pow(r, i) * a;
    }
    return sum;
}

// Function to calculate the nth term of a geometric series
double geometric_series_term(double a, double r, int n) {
    return pow(r, n-1) * a;
}

// Function to calculate the common ratio of a geometric series
double geometric_series_ratio(double a, double b, int n) {
    return pow(b/a, 1.0/n);
}

int main() {
    double a, b, r;
    int n;

    // Input values for the geometric series
    printf("Enter the first term of the geometric series: ");
    scanf("%lf", &a);

    printf("Enter the common ratio of the geometric series: ");
    scanf("%lf", &r);

    printf("Enter the number of terms in the geometric series: ");
    scanf("%d", &n);

    // Calculate the sum of the geometric series
    double sum = geometric_series_sum(a, r, n);

    // Calculate the nth term of the geometric series
    double term = geometric_series_term(a, r, n);

    // Calculate the common ratio of the geometric series
    double ratio = geometric_series_ratio(a, b, n);

    // Output the results
    printf("The sum of the geometric series is: %lf\n", sum);
    printf("The %dth term of the geometric series is: %lf\n", n, term);
    printf("The common ratio of the geometric series is: %lf\n", ratio);

    return 0;
}