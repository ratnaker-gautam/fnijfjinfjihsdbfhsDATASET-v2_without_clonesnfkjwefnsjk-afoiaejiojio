//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1000
#define PI 3.14159265358979323846

/* Function to compute FFT of a sequence */
void fft(double x[], int n)
{
    int i, j, k, l;
    double theta, w, wk;
    double *v;

    /* Allocate memory for temporary array */
    v = (double *) malloc(n * sizeof(double));

    /* Compute twiddle factors */
    theta = 2.0 * PI / n;
    w = cos(theta);
    wk = sin(theta);

    /* Compute FFT */
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (i == j)
            {
                v[j] = x[i];
            }
            else
            {
                v[j] = 0.0;
            }
        }

        /* Perform butterfly operation */
        for (l = 1; l < n; l++)
        {
            theta = l * theta;
            w = cos(theta);
            wk = sin(theta);

            for (k = 0; k < n / 2; k++)
            {
                double temp = v[k] * w - v[k + l / 2] * wk;
                v[k] += v[k + l / 2] * w + temp * wk;
                v[k + l / 2] = temp;
            }
        }

        /* Copy results back to x */
        for (j = 0; j < n; j++)
        {
            x[j] = v[j];
        }
    }

    free(v);
}

/* Function to compute DFT of a sequence */
void dft(double x[], int n)
{
    int i, j, k;
    double theta, w;

    /* Compute twiddle factors */
    theta = 2.0 * PI / n;
    w = cos(theta);

    /* Compute DFT */
    for (i = 0; i < n; i++)
    {
        double sum = 0.0;

        for (j = 0; j < n; j++)
        {
            sum += x[j] * w;
            w *= -1.0;
        }

        x[i] = sum;
    }
}

/* Function to generate a complex signal */
void generatesignal(double x[], int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        x[i] = i * 2.0;
    }
}

int main()
{
    int n;
    double x[N];

    /* Get input from user */
    printf("Enter the length of the sequence: ");
    scanf("%d", &n);

    /* Generate signal */
    generatesignal(x, n);

    /* Compute FFT */
    printf("FFT of the signal:\n");
    fft(x, n);

    /* Compute DFT */
    printf("DFT of the signal:\n");
    dft(x, n);

    return 0;
}