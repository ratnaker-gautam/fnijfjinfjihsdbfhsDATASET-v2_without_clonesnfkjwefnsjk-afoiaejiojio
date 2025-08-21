//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    int n, i, j, k;
    double x, y, z, sum = 0;
    char choice;

    printf("Enter the number of terms for the series: ");
    scanf("%d", &n);

    printf("Enter the value of x: ");
    scanf("%lf", &x);

    printf("Enter the series type:\n");
    printf("1. Geometric series\n");
    printf("2. Fibonacci series\n");
    printf("3. Harmonic series\n");
    scanf("%c", &choice);

    switch(choice) {
        case '1':
            printf("Enter the common ratio: ");
            scanf("%lf", &y);
            sum = (1 - pow(y, n)) / (1 - y);
            printf("The sum of the geometric series is %.4lf\n", sum);
            break;
        case '2':
            printf("Enter the first two terms of the series: ");
            scanf("%lf %lf", &x, &y);
            for(i = 3; i <= n; i++) {
                z = x + y;
                x = y;
                y = z;
            }
            sum = x + y;
            printf("The sum of the Fibonacci series is %.4lf\n", sum);
            break;
        case '3':
            for(i = 1; i <= n; i++) {
                sum += 1.0 / i;
            }
            printf("The sum of the harmonic series is %.4lf\n", sum);
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}