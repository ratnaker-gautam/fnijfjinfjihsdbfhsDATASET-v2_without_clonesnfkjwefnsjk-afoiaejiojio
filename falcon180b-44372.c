//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define E 2.71828182845904523536

// Function to calculate the value of e^x
double exponential(double x) {
    return pow(E, x);
}

// Function to calculate the value of sin(x)
double sine(double x) {
    return sin(x);
}

// Function to calculate the value of cos(x)
double cosine(double x) {
    return cos(x);
}

// Function to calculate the value of log(x)
double logarithm(double x) {
    return log(x);
}

// Function to calculate the value of sqrt(x)
double squareRoot(double x) {
    return sqrt(x);
}

int main() {
    double x;
    int choice;
    double result;
    clock_t start, end;
    double cpu_time_used;

    printf("Select an operation:\n");
    printf("1. e^x\n");
    printf("2. sin(x)\n");
    printf("3. cos(x)\n");
    printf("4. log(x)\n");
    printf("5. sqrt(x)\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter the value of x: ");
            scanf("%lf", &x);
            result = exponential(x);
            printf("Result: %lf\n", result);
            break;
        case 2:
            printf("Enter the value of x: ");
            scanf("%lf", &x);
            result = sine(x);
            printf("Result: %lf\n", result);
            break;
        case 3:
            printf("Enter the value of x: ");
            scanf("%lf", &x);
            result = cosine(x);
            printf("Result: %lf\n", result);
            break;
        case 4:
            printf("Enter the value of x: ");
            scanf("%lf", &x);
            result = logarithm(x);
            printf("Result: %lf\n", result);
            break;
        case 5:
            printf("Enter the value of x: ");
            scanf("%lf", &x);
            result = squareRoot(x);
            printf("Result: %lf\n", result);
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }

    start = clock();
    for(int i=0; i<1000000; i++) {
        result = exponential(i);
    }
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("CPU time used: %lf seconds\n", cpu_time_used);

    return 0;
}