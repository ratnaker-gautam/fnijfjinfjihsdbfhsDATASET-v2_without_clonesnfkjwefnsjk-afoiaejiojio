//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1024

float x[N];
float y[N];

void generate_signal(void)
{
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (float) i / (N - 1) * 2 * PI;
        y[i] = sin(x[i]);
    }
}

void apply_filter(float b[3], float a[3])
{
    int n;
    float x_n, y_n, sum = 0.0;
    
    for (n = 0; n < N; n++) {
        x_n = x[n];
        y_n = y[n];
        sum += b[0] * y_n + b[1] * y[n - 1] + b[2] * y[n - 2] - a[1] * x_n - a[2] * x[n - 1] - a[3] * x[n - 2];
        y[n] = sum;
    }
}

int main(void)
{
    int i;
    float b[] = {1.0, -2.0, 1.0};
    float a[] = {1.0, -2.41421356237309504880, 1.41421356237309504880};
    
    generate_signal();
    
    for (i = 0; i < 10; i++) {
        apply_filter(b, a);
    }
    
    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    
    return 0;
}