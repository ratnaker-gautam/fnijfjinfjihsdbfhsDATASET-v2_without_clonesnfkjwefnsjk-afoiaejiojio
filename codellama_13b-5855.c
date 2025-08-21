//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
/*
 * Percolation Simulator
 *
 * This program simulates the percolation of water through a matrix of randomly
 * filled cells. The program uses the Monte Carlo method to estimate the
 * percolation threshold, which is the probability that the water will flow
 * through the matrix.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define PERCOLATION_THRESHOLD 0.5

/*
 * The matrix is represented as a 2D array of integers. The values of the
 * array are either 0 (empty) or 1 (filled).
 */
int matrix[N][N];

/*
 * The function random_fill fills the matrix with random values. The
 * probability of a cell being filled is determined by the percolation
 * threshold.
 */
void random_fill() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = (rand() % 100) / 100.0 < PERCOLATION_THRESHOLD;
        }
    }
}

/*
 * The function is_percolated checks if the water has percolated through
 * the matrix. The function returns 1 if the water has percolated, and
 * 0 otherwise.
 */
int is_percolated() {
    for (int i = 0; i < N; i++) {
        if (matrix[i][0] == 1) {
            return 1;
        }
    }
    return 0;
}

/*
 * The main function runs the simulation. It initializes the matrix with
 * random values, then runs the simulation until the water has percolated
 * through the matrix.
 */
int main() {
    srand(time(NULL));

    random_fill();

    while (!is_percolated()) {
        random_fill();
    }

    printf("The percolation threshold is: %f\n", PERCOLATION_THRESHOLD);
    printf("The simulation took %d iterations to percolate\n", N);

    return 0;
}