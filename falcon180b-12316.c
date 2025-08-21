//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 256 // length of signal
#define M 256 // length of filter
#define PI 3.14159265358979323846

int main()
{
    int i, j;
    double x[N], y[N]; // signal and filtered signal
    double h[M]; // filter coefficients
    double sum = 0.0;

    // generate signal
    for (i = 0; i < N; i++)
    {
        x[i] = sin(2 * PI * i / N);
    }

    // apply low-pass filter
    for (i = 0; i < M; i++)
    {
        h[i] = 1.0 / (double)M;
    }
    for (i = 0; i < N; i++)
    {
        sum = 0.0;
        for (j = 0; j < M; j++)
        {
            if (i - j >= 0)
            {
                sum += h[j] * x[i - j];
            }
        }
        y[i] = sum;
    }

    // print results
    printf("Original signal:\n");
    for (i = 0; i < N; i++)
    {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for (i = 0; i < N; i++)
    {
        printf("%f ", y[i]);
    }
    printf("\n");

    return 0;
}