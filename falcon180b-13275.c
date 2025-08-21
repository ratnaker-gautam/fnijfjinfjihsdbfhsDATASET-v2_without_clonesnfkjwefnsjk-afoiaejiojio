//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

int main()
{
    double x[N], y[N], h[N];
    int i, n;
    double sum = 0;

    for (i = 0; i < N; i++)
    {
        x[i] = sin(2 * PI * i / N);
    }

    for (n = 1; n <= 10; n++)
    {
        for (i = 0; i < N; i++)
        {
            h[i] = sin(2 * PI * i / N) / (double) N;
        }

        for (i = 0; i < N; i++)
        {
            sum = 0;

            for (int k = 0; k < N; k++)
            {
                sum += x[k] * h[k - i];
            }

            y[i] = sum;
        }

        for (i = 0; i < N; i++)
        {
            x[i] = y[i];
        }
    }

    printf("The 10th order low pass filter output:\n");

    for (i = 0; i < N; i++)
    {
        printf("%lf\n", y[i]);
    }

    return 0;
}