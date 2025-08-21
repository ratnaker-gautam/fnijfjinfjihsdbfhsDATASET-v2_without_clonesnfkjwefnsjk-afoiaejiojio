//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: calm
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

//Define the circuit elements
#define C 1
#define R 1000
#define L 0.00001

//Define the time step
#define dt 0.0001

//Define the number of time steps
#define N 1000

//Define the initial conditions
double vc0=1;
double i0=0;

//Define the time array
double t[N];

//Define the voltage and current arrays
double vc[N];
double i[N];

//Define the function for calculating the voltage
double calc_vc(double t, double vc0, double i0)
{
    return vc0*exp(-t/R*C);
}

//Define the function for calculating the current
double calc_i(double t, double vc0, double i0)
{
    return (vc0-i0*R)/R*C;
}

int main()
{
    //Calculate the time array
    for(int n=0; n<N; n++)
    {
        t[n]=n*dt;
    }

    //Calculate the voltage and current arrays
    for(int n=0; n<N; n++)
    {
        vc[n]=calc_vc(t[n], vc0, i0);
        i[n]=calc_i(t[n], vc0, i0);
    }

    //Print the results
    for(int n=0; n<N; n++)
    {
        printf("Time: %lf, Voltage: %lf, Current: %lf\n", t[n], vc[n], i[n]);
    }

    return 0;
}