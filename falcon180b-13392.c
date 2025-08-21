//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000 // number of trials

// function prototypes
double calc_pi(int n);
int count_odds(int n);

int main() {
    int i, odd_count;
    double pi;
    srand(time(NULL)); // seed the random number generator with current time

    // calculate pi using the Monte Carlo method
    pi = 4.0 * calc_pi(N) / N;

    // calculate the number of odd numbers in the range [1, N]
    odd_count = count_odds(N);

    // estimate the probability of an alien invasion
    double prob = (double) odd_count / N;

    // print results
    printf("Estimated value of pi: %.6f\n", pi);
    printf("Probability of an alien invasion: %.6f\n", prob);

    return 0;
}

// calculate pi using the Monte Carlo method
double calc_pi(int n) {
    int i, count = 0;
    for (i = 0; i < n; i++) {
        double x = (double) rand() / RAND_MAX;
        double y = (double) rand() / RAND_MAX;
        if (x*x + y*y <= 1.0) {
            count++;
        }
    }
    return (4.0 * count) / n;
}

// count the number of odd numbers in the range [1, n]
int count_odds(int n) {
    int i, count = 0;
    for (i = 1; i <= n; i++) {
        if (i % 2!= 0) {
            count++;
        }
    }
    return count;
}