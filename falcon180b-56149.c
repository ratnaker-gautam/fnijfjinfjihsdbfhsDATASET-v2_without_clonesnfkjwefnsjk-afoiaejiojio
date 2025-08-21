//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define N 1000 /* number of points */
#define M 100 /* length of filter */
#define PI 3.14159265358979323846 /* value of pi */
#define FS 1000 /* sampling frequency */
#define F_CUTOFF 200 /* cutoff frequency */
#define A 0.99 /* filter coefficient */
#define B 0.01 /* filter coefficient */

double x[N], y[N], z[N]; /* input signal, output signal, impulse response */
double h[M]; /* filter coefficients */

void main()
{
    int i, j;
    double t, sum=0.0;

    /* generate input signal */
    for(i=0; i<N; i++)
    {
        x[i] = sin(2*PI*FS*i/N);
    }

    /* generate filter coefficients */
    for(i=0; i<M; i++)
    {
        h[i] = A*exp(-i*PI*F_CUTOFF/FS);
    }

    /* convolution */
    for(i=0; i<N-M; i++)
    {
        sum = 0.0;
        for(j=0; j<M; j++)
        {
            sum += h[j]*x[i+j];
        }
        y[i] = sum;
    }

    /* plot input signal */
    printf("Input signal:\n");
    for(i=0; i<N; i++)
    {
        printf("%d ", (int)x[i]);
    }
    printf("\n");

    /* plot impulse response */
    printf("Impulse response:\n");
    for(i=0; i<M; i++)
    {
        printf("%d ", (int)h[i]);
    }
    printf("\n");

    /* plot output signal */
    printf("Output signal:\n");
    for(i=0; i<N; i++)
    {
        printf("%d ", (int)y[i]);
    }
    printf("\n");
}