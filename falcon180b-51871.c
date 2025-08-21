//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: ephemeral
#include<stdio.h>
#include<math.h>

int main()
{
    int n;
    float x[100],y[100],sum=0;
    float fc=1000; //cutoff frequency
    float fs=2000; //sampling frequency
    int i,j,k;

    printf("Enter the number of samples: ");
    scanf("%d",&n);

    printf("Enter the signal values:\n");
    for(i=0;i<n;i++)
    {
        scanf("%f",&x[i]);
    }

    for(i=0;i<n;i++)
    {
        sum=sum+x[i];
    }

    printf("The mean value of the signal is: %f\n",sum/n);

    for(i=0;i<n;i++)
    {
        y[i]=x[i]-sum/n;
    }

    for(i=0;i<n;i++)
    {
        sum=sum+y[i]*y[i];
    }

    printf("The variance of the signal is: %f\n",sum/n);

    for(i=0;i<n;i++)
    {
        y[i]=y[i]*32768;
    }

    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            if(i==j)
            {
                continue;
            }
            else
            {
                k=i+j;
                if(k>=n)
                {
                    k=k-n;
                }
                sum=sum+(y[i]*conj(y[j])*cos(2*M_PI*fc*k/fs));
            }
        }
    }

    printf("The Fourier transform of the signal is:\n");
    for(i=0;i<n;i++)
    {
        printf("%f\t",y[i]);
    }

    return 0;
}