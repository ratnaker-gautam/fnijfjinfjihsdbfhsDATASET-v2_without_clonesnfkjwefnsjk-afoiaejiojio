//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int n;
    double x, y, result;

    printf("Enter the value of n: ");
    scanf("%d", &n);

    printf("Enter the value of x: ");
    scanf("%lf", &x);

    switch (n) {
        case 1:
            result = sqrt(x);
            printf("The square root of %lf is %lf\n", x, result);
            break;
        case 2:
            result = pow(x, 2);
            printf("The square of %lf is %lf\n", x, result);
            break;
        case 3:
            result = ceil(x);
            printf("The ceiling of %lf is %lf\n", x, result);
            break;
        case 4:
            result = floor(x);
            printf("The floor of %lf is %lf\n", x, result);
            break;
        case 5:
            result = round(x);
            printf("The rounded value of %lf is %lf\n", x, result);
            break;
        case 6:
            result = log(x);
            printf("The natural logarithm of %lf is %lf\n", x, result);
            break;
        case 7:
            result = exp(x);
            printf("The exponential value of %lf is %lf\n", x, result);
            break;
        case 8:
            result = sin(x);
            printf("The sine of %lf is %lf\n", x, result);
            break;
        case 9:
            result = cos(x);
            printf("The cosine of %lf is %lf\n", x, result);
            break;
        case 10:
            result = tan(x);
            printf("The tangent of %lf is %lf\n", x, result);
            break;
        default:
            printf("Invalid input\n");
    }

    return 0;
}