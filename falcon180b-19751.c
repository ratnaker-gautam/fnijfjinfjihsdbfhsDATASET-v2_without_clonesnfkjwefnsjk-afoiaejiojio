//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: standalone
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define PI 3.141592653589793238
#define N 1000

void DFT(double x[], int n);
void inverseDFT(double x[], int n);

int main()
{
    double x[N];
    int i;

    // Fill the array with random numbers
    for(i=0;i<N;i++)
    {
        x[i] = rand() % 100;
    }

    // Perform DFT
    DFT(x,N);

    // Apply a high-pass filter
    for(i=0;i<N/2;i++)
    {
        x[i] = 0;
    }

    // Inverse DFT
    inverseDFT(x,N);

    // Print the result
    for(i=0;i<N;i++)
    {
        printf("%d\t",(int)x[i]);
    }

    return 0;
}

// DFT function
void DFT(double x[], int n)
{
    int i,j,k;
    double w,temp;
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            w = 2*PI*i*j/n;
            temp = 0;
            for(k=0;k<n;k++)
            {
                temp += x[k]*cos(w*k);
            }
            x[j] = temp;
        }
    }
}

// Inverse DFT function
void inverseDFT(double x[], int n)
{
    int i,j,k;
    double w,temp;
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            w = 2*PI*i*j/n;
            temp = 0;
            for(k=0;k<n;k++)
            {
                temp += x[k]*cos(w*k);
            }
            x[j] = temp;
        }
    }
}