//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000
#define L 10.0
#define dt 0.01
#define m 1.0
#define k 100.0
#define T 0.5

double x[N], v[N], f[N];

void init()
{
    int i;
    for(i=0; i<N; i++)
    {
        x[i] = L*(i-N/2)/(N/2);
        v[i] = 0.0;
    }
}

void verlet()
{
    int i;
    double dx, dv;

    for(i=0; i<N-1; i++)
    {
        dx = x[i+1] - x[i];
        dv = (v[i+1] - v[i])/dt;
        f[i] = k*(dx - dv*dt);
        v[i+1] = v[i] + dv*dt + f[i]*dt/m;
        x[i+1] = x[i] + v[i]*dt;
    }

    for(i=N-1; i>=0; i--)
    {
        dx = x[i] - x[i-1];
        dv = (v[i] - v[i-1])/dt;
        f[i] = k*(dx + dv*dt);
        v[i] = v[i-1] + dv*dt + f[i]*dt/m;
        x[i] = x[i-1] + v[i]*dt;
    }
}

void output()
{
    int i;
    for(i=0; i<N; i++)
    {
        printf("%lf %lf\n", x[i], v[i]);
    }
}

int main()
{
    srand(time(NULL));

    init();

    int i;
    for(i=0; i<N; i++)
    {
        x[i] += (double)rand()/(RAND_MAX/10.0);
        v[i] += (double)rand()/(RAND_MAX/100.0);
    }

    int j;
    for(j=0; j<100; j++)
    {
        verlet();
        output();
        printf("\n");
    }

    return 0;
}