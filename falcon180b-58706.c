//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: energetic
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define PI 3.14159265358979323846
#define N 1024
#define fs 44100

int main()
{
    int i,j;
    double x[N],y[N],sum=0,sum_sq=0;
    double fc=440; // frequency of the sine wave
    double t=1/fs; // sampling period
    double wc=2*PI*fc; // angular frequency
    double wc_k=2*PI*fc*t; // sampling frequency equivalent of wc
    int k;

    // generating the sine wave
    for(i=0;i<N;i++)
    {
        x[i]=sin(wc*(i*t));
    }

    // calculating the fourier transform
    for(j=0;j<N;j++)
    {
        for(i=0;i<N;i++)
        {
            y[j]+=x[i]*cos(2*PI*j*i/N);
        }
    }

    // calculating the magnitude of the fourier transform
    for(j=0;j<N/2;j++)
    {
        sum_sq+=y[j]*y[j];
    }

    sum=sqrt(sum_sq);

    // calculating the phase angle of the fourier transform
    for(j=0;j<N/2;j++)
    {
        y[j]=y[j]/sum;
    }

    // printing the fourier transform
    printf("The fourier transform of the signal is:\n");
    for(j=0;j<N/2;j++)
    {
        printf("%lf\t",y[j]);
    }

    return 0;
}