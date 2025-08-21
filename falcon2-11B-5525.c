//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: realistic
#include <stdio.h>
#include <math.h>

#define N 2048

void fft(float x[N], float y[N]);

int main()
{
    float x[N];
    float y[N];
    float phase_step = 2.0 * M_PI / N;

    for (int i = 0; i < N; i++)
    {
        x[i] = (float)i / N;
    }

    fft(x, y);

    for (int i = 0; i < N; i++)
    {
        printf("Re(x[%d]) = %.6f\t", i, y[i]);
        printf("Im(x[%d]) = %.6f\n", i, y[i] * cos(phase_step * i));
    }

    return 0;
}

void fft(float x[N], float y[N])
{
    float c[N];
    float p[N];
    float two_pi = 2.0 * M_PI;

    for (int k = 0; k < N / 2; k++)
    {
        for (int j = 0; j < N; j++)
        {
            int i = N - j - 1;
            c[i] = (x[i] + x[i + k]) * cos(two_pi * k / N);
            p[i] = (x[i] - x[i + k]) * sin(two_pi * k / N);
        }

        for (int j = 0; j < N; j++)
        {
            int i = j;
            y[i] = c[i];
            x[i] = p[i];
        }
    }
}