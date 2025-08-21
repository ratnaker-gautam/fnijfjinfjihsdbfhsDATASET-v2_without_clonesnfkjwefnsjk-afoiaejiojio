//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the length of the signal
#define N 1000

int main()
{
    double x[N]; // Signal vector
    double y[N]; // Filtered signal vector
    double h[5]; // Filter coefficients
    int i; // Loop counter

    // Initialize the signal vector with random values
    for (i = 0; i < N; i++)
    {
        x[i] = rand() % 100;
    }

    // Define the filter coefficients
    h[0] = 1;
    h[1] = -1;
    h[2] = 1;
    h[3] = -1;
    h[4] = 1;

    // Apply the filter
    for (i = 0; i < N; i++)
    {
        y[i] = 0;
        for (int j = 0; j < 5; j++)
        {
            y[i] += h[j] * x[i - j];
        }
    }

    // Print the original and filtered signals
    printf("Original signal:\n");
    for (i = 0; i < N; i++)
    {
        printf("%d ", x[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for (i = 0; i < N; i++)
    {
        printf("%d ", y[i]);
    }
    printf("\n");

    return 0;
}