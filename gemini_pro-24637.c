//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_POINTS 10000
#define MAX_RETRIES 10

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate random data points
    double data[MAX_DATA_POINTS];
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        data[i] = (double) rand() / RAND_MAX;
    }

    // Calculate mean and standard deviation
    double mean, stddev;
    int num_retries = 0;
    do {
        // Calculate mean
        mean = 0.0;
        for (int i = 0; i < MAX_DATA_POINTS; i++) {
            mean += data[i];
        }
        mean /= MAX_DATA_POINTS;

        // Calculate standard deviation
        stddev = 0.0;
        for (int i = 0; i < MAX_DATA_POINTS; i++) {
            stddev += pow(data[i] - mean, 2);
        }
        stddev /= MAX_DATA_POINTS;
        stddev = sqrt(stddev);

        // Check if standard deviation is too large
        num_retries++;
        if (stddev > 1.0) {
            // Generate new random data points
            for (int i = 0; i < MAX_DATA_POINTS; i++) {
                data[i] = (double) rand() / RAND_MAX;
            }
        }
    } while (stddev > 1.0 && num_retries < MAX_RETRIES);

    // Print results
    if (num_retries < MAX_RETRIES) {
        printf("Mean: %.2f\n", mean);
        printf("Standard deviation: %.2f\n", stddev);
    } else {
        printf("Error: Standard deviation is too large after %d retries. Aborting.\n", MAX_RETRIES);
    }

    return 0;
}