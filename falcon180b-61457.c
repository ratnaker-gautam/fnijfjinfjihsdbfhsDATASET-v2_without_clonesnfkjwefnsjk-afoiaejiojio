//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: imaginative
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<complex.h>

#define PI 3.14159265358979323846
#define N 1000 //number of samples
#define fs 1000 //sampling frequency
#define fc 50 //cutoff frequency
#define Ts 1/fs //sampling period

int main()
{
    int i,j;
    double t,x[N];
    double y[N],y1[N];
    double h[4],b[2],a[2],c[2];
    double sum1,sum2;

    //initialize the input signal
    for(i=0;i<N;i++)
    {
        t=(double)i*Ts;
        x[i]=sin(2*PI*50*t)+0.5*sin(2*PI*120*t)+0.3*sin(2*PI*250*t);
    }

    //design the filter coefficients
    for(i=0;i<4;i++)
    {
        h[i]=0;
        for(j=0;j<N;j++)
        {
            h[i]+=exp(-2*PI*fc*j*Ts/N)*sin(2*PI*fc*i*j*Ts/N);
        }
        h[i]/=N;
    }

    //apply the filter to the input signal
    for(i=0;i<N;i++)
    {
        sum1=0;
        sum2=0;
        for(j=0;j<4;j++)
        {
            sum1+=h[j]*x[(i-j+N)%N];
            sum2+=h[j]*x[(i+j)%N];
        }
        y1[i]=sum1;
    }

    //apply the filter again to get the final output
    for(i=0;i<N;i++)
    {
        sum1=0;
        sum2=0;
        for(j=0;j<4;j++)
        {
            sum1+=h[j]*y1[(i-j+N)%N];
            sum2+=h[j]*y1[(i+j)%N];
        }
        y[i]=sum1;
    }

    //plot the input and output signals
    FILE *fp;
    fp=fopen("signal.txt","w");
    for(i=0;i<N;i++)
    {
        fprintf(fp,"%lf %lf\n",t,x[i]);
        t+=Ts;
    }
    fclose(fp);

    fp=fopen("filtered_signal.txt","w");
    for(i=0;i<N;i++)
    {
        fprintf(fp,"%lf %lf\n",t,y[i]);
        t+=Ts;
    }
    fclose(fp);

    return 0;
}