//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 256
#define PI 3.14159265358979323846

void DFT(double x[], double X[])
{
    int n, k, m;
    double w, W;
    double even[N], odd[N];

    for(n = 0; n < N; n++)
    {
        even[n] = x[n];
        odd[n] = 0;
    }

    for(m = 1; m < N; m *= 2)
    {
        for(n = 0; n < N; n += 2*m)
        {
            for(k = 0; k < m; k++)
            {
                w = cos(2*PI*k/m);
                W = cos(2*PI*k/(2*m));
                even[n+k] += w*even[n+m-1-k];
                odd[n+k] += W*odd[n+m-1-k];
            }
        }

        for(n = 0; n < N; n += 2*m)
        {
            for(k = 0; k < m; k++)
            {
                w = cos(2*PI*k/m);
                W = cos(2*PI*k/(2*m));
                even[n+k] -= w*odd[n+m-1-k];
                odd[n+k] += W*even[n+m-1-k];
            }
        }
    }

    for(n = 0; n < N; n++)
    {
        X[n] = even[n];
    }
}

int main()
{
    int i;
    double x[N], X[N];

    for(i = 0; i < N; i++)
    {
        x[i] = (double)i/N;
    }

    DFT(x, X);

    for(i = 0; i < N; i++)
    {
        printf("X[%d] = %lf\n", i, X[i]);
    }

    return 0;
}