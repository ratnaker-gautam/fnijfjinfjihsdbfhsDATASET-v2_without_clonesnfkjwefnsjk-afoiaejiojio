//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {

//initialize random seed with current time
    struct tm* timeinfo;
    time_t now;
    time(&now);
    timeinfo = localtime(&now);
    srand(timeinfo->tm_sec);

    int a, b, c;
    printf("Enter three integers: ");
    scanf("%d %d %d", &a, &b, &c);

    //calculate sum of squares of numbers
    int sum = pow(a, 2) + pow(b, 2) + pow(c, 2);
    printf("The sum of squares of %d, %d and %d is %d\n", a, b, c, sum);

    //calculate average of three numbers
    double avg = (double)(a + b + c) / 3;
    printf("The average of %d, %d and %d is %.2lf\n", a, b, c, avg);

    //calculate factorial of a number
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);
    int fact = 1;
    for(int i = 1; i <= n; i++) {
        fact *= i;
    }
    printf("The factorial of %d is %d\n", n, fact);

    //calculate greatest common divisor of two numbers
    int num1, num2;
    printf("Enter two numbers: ");
    scanf("%d %d", &num1, &num2);
    int gcd = 1;
    for(int i = 1; i <= num1 && i <= num2; i++) {
        if(num1 % i == 0 && num2 % i == 0) {
            gcd = i;
        }
    }
    printf("The greatest common divisor of %d and %d is %d\n", num1, num2, gcd);

    //calculate Fibonacci series up to a given number
    int nterms;
    printf("Enter the number of terms in the Fibonacci series: ");
    scanf("%d", &nterms);
    int fib1 = 0, fib2 = 1, fib;
    printf("Fibonacci series up to %d terms:\n", nterms);
    for(int i = 0; i < nterms; i++) {
        printf("%d ", fib1);
        fib = fib1 + fib2;
        fib1 = fib2;
        fib2 = fib;
    }
    printf("\n");

    return 0;
}