//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: irregular
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define N 100
#define PI 3.14159265358979323846
#define FS 44100
#define F_CUTOFF 500
#define F_SAMPLING 44100
#define N_FILTER_TAPS 100

int main()
{
    int i,j;
    float x[N],y[N],h[N_FILTER_TAPS],sum=0;
    FILE *fp;

    //generate a sine wave
    for(i=0;i<N;i++)
    {
        x[i] = sin(2*PI*i*50/FS);
    }

    //low pass filter design
    for(i=0;i<N_FILTER_TAPS;i++)
    {
        h[i] = 0;
        for(j=0;j<N;j++)
        {
            h[i] += x[j]*cos(2*PI*j*i/N);
        }
    }

    //filter the sine wave
    for(i=0;i<N;i++)
    {
        sum = 0;
        for(j=0;j<N_FILTER_TAPS;j++)
        {
            sum += h[j]*x[(i-j+N)%N];
        }
        y[i] = sum;
    }

    //save the filtered signal to a file
    fp = fopen("filtered_signal.txt","w");
    for(i=0;i<N;i++)
    {
        fprintf(fp,"%f\n",y[i]);
    }
    fclose(fp);

    return 0;
}