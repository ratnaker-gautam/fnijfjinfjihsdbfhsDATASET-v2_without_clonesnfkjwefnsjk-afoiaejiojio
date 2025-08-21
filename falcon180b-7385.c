//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define Fs 44100
#define PI 3.14159265358979323846
#define TWOPI 6.28318530717958647693

int main()
{
    float x[N], y[N], freq, gain;
    int i, j, k, n;
    double theta, w;
    complex float c, d, z;

    printf("Enter frequency (Hz): ");
    scanf("%f", &freq);

    printf("Enter gain: ");
    scanf("%f", &gain);

    for (i = 0; i < N; i++)
    {
        x[i] = 0;
    }

    for (i = 0; i < N; i++)
    {
        y[i] = 0;
    }

    for (i = 0; i < N; i++)
    {
        theta = (double) i * (double) freq * (double) TWOPI / (double) Fs;
        c = cos(theta);
        d = sin(theta);
        z = c + d * 1i;
        w = pow(z, (double) N);
        x[i] = creal(w);
        y[i] = cimag(w);
    }

    for (i = 0; i < N; i++)
    {
        x[i] = x[i] * gain;
        y[i] = y[i] * gain;
    }

    for (i = 0; i < N; i++)
    {
        printf("%f %f\n", x[i], y[i]);
    }

    return 0;
}