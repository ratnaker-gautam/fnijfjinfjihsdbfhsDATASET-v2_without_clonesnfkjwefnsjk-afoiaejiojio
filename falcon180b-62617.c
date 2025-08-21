//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    // Define the signal
    int N = 1000; // Number of samples
    double x[N]; // Signal vector
    for (int i = 0; i < N; i++)
    {
        x[i] = sin(2*M_PI*i/N); // Sine wave with frequency 1 Hz
    }

    // Define the filter
    double h[5]; // Filter coefficients
    h[0] = 1;
    h[1] = -1;
    h[2] = 1;
    h[3] = -1;
    h[4] = 1; // Moving average filter

    // Apply the filter
    double y[N]; // Filtered signal vector
    for (int i = 0; i < N; i++)
    {
        double sum = 0;
        for (int j = 0; j < 5; j++)
        {
            sum += x[(i-j+N)%N]*h[j];
        }
        y[i] = sum/5;
    }

    // Plot the signal and filtered signal
    FILE *f1 = fopen("signal.txt", "w");
    for (int i = 0; i < N; i++)
    {
        fprintf(f1, "%f\n", x[i]);
    }
    fclose(f1);

    FILE *f2 = fopen("filtered_signal.txt", "w");
    for (int i = 0; i < N; i++)
    {
        fprintf(f2, "%f\n", y[i]);
    }
    fclose(f2);

    return 0;
}